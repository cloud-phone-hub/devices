package com.cdh.ims;

import android.content.AttributionSource;
import android.content.ContentResolver;
import android.content.ContentUris;
import android.content.ContentValues;
import android.content.Context;
import android.content.ContextWrapper;
import android.database.Cursor;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.net.NetworkSpecifier;
import android.net.TelephonyNetworkSpecifier;
import android.net.Uri;
import android.os.Binder;
import android.os.Bundle;
import android.os.Handler;
import android.os.IBinder;
import android.os.Looper;
import android.os.Process;
import android.telephony.SubscriptionInfo;
import android.telephony.SubscriptionManager;
import android.telephony.TelephonyManager;
import android.util.Log;
import android.util.Xml;

import org.xmlpull.v1.XmlPullParser;

import android.system.ErrnoException;
import android.system.Os;
import android.system.OsConstants;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.io.Writer;
import java.lang.reflect.Field;
import java.nio.charset.StandardCharsets;
import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;

/**
 * 常驻蜂窝 APN 预置补齐与 IMS 承载网请求守护（对齐真机 com.mediatek.ims / ImsService 行为）。
 *
 * 运行于 uid=1001 (radio)：
 * 1. 检查当前插卡 PLMN 在 telephony.db 中是否具备 default 与 ims 接入点；若国行/精简底包缺失广电(46015)或
 *    海外运营商(如美国 T-Mobile/AT&T/Verizon、英/日/韩/东南亚等)条目，从 /vendor/etc/cph-apns-preset.xml
 *    无侵入补齐至 content://telephony/carriers（不触碰 super.img / product.img）；
 * 2. 复用系统已安装 IMS 包（如 com.mediatek.ims）上下文向 ConnectivityService 发起
 *    TRANSPORT_CELLULAR + NET_CAPABILITY_IMS 请求，驱动 DataNetworkController 自动拉起 apn="ims" (ccmni0)。
 */
public final class ImsNetAgent {
    private static final String TAG = "CphImsNetAgent";
    private static final String PRESET_APNS_XML = "/vendor/etc/cph-apns-preset.xml";
    // 宿主经 hvc7 通道（service_daemon 的 cmd.exec）写入的单行命令 FIFO；
    // 结果写到旁路文件供宿主回读。放 /data/system 而不是 /data/local/tmp：
    // 后者是 shell:shell 0771，本进程 uid=system 无法创建；/data/system 是 system:system 0775。
    // 两个文件建好后 chmod 0666，宿主（root/pioneer 或 adb shell）都能读写。
    private static final String NETCTL_DIR = "/data/system";
    private static final String NETCTL_FIFO = NETCTL_DIR + "/cdh-netctl.fifo";
    private static final String NETCTL_RESULT = NETCTL_DIR + "/cdh-netctl.result";
    // TelephonyManager.DATA_ENABLED_REASON_USER
    private static final int DATA_ENABLED_REASON_USER = 0;
    private static final Uri CARRIERS_URI = Uri.parse("content://telephony/carriers");
    private static final String[] CANDIDATE_PKGS = new String[] {
        "com.android.settings",
        "android",
        "com.mediatek.ims",
        "org.codeaurora.ims",
        "com.shannon.imsservice",
        "com.spreadtrum.ims",
        "com.android.phone",
        "com.android.shell",
    };

    private static final class PresetApn {
        final String carrier;
        final String mcc;
        final String mnc;
        final String apn;
        final String type;
        final String protocol;
        final String roamingProtocol;
        final String mmsc;
        final String mmsProxy;
        final String mmsPort;

        PresetApn(String carrier, String mcc, String mnc, String apn, String type,
                  String protocol, String roamingProtocol, String mmsc, String mmsProxy, String mmsPort) {
            this.carrier = carrier;
            this.mcc = mcc;
            this.mnc = mnc;
            this.apn = apn;
            this.type = type;
            this.protocol = protocol;
            this.roamingProtocol = roamingProtocol;
            this.mmsc = mmsc;
            this.mmsProxy = mmsProxy;
            this.mmsPort = mmsPort;
        }
    }

    private final Context pkgContext;
    private final ConnectivityManager cm;
    private final SubscriptionManager sm;
    private final TelephonyManager tm;
    private final Handler handler;
    private final Set<String> provisionedNumerics = new HashSet<>();
    private final Set<String> syncedCarrierConfigs = new HashSet<>();
    private int activeSubId = -1;
    private boolean imsConnected = false;
    private int apnRetryCount = 0;
    private ConnectivityManager.NetworkCallback activeCallback = null;

    private ImsNetAgent(Context pkgContext, ConnectivityManager cm,
                        SubscriptionManager sm, TelephonyManager tm, Handler handler) {
        this.pkgContext = pkgContext;
        this.cm = cm;
        this.sm = sm;
        this.tm = tm;
        this.handler = handler;
    }

    public static void main(String[] args) {
        try {
            Looper.prepareMainLooper();
            Context sysCtx = obtainSystemContext();
            Context callerCtx = resolveRadioPackageContext(sysCtx);
            ConnectivityManager cm =
                (ConnectivityManager) callerCtx.getSystemService("connectivity");
            SubscriptionManager sm =
                (SubscriptionManager) callerCtx.getSystemService("telephony_subscription_service");
            TelephonyManager tm =
                (TelephonyManager) callerCtx.getSystemService("phone");
            if (cm == null) {
                Log.e(TAG, "ConnectivityManager unavailable");
                return;
            }
            Handler h = new Handler(Looper.myLooper());
            ImsNetAgent agent = new ImsNetAgent(callerCtx, cm, sm, tm, h);
            agent.startNetCtl();
            h.post(agent::reconcile);
            Looper.loop();
        } catch (Throwable t) {
            Log.e(TAG, "fatal error in ImsNetAgent", t);
        }
    }

    private static Context obtainSystemContext() throws Exception {
        Class<?> atClass = Class.forName("android.app.ActivityThread");
        Method sysMain = atClass.getMethod("systemMain");
        Object at = sysMain.invoke(null);
        Method getSysCtx = atClass.getMethod("getSystemContext");
        return (Context) getSysCtx.invoke(at);
    }

    private static Context resolveRadioPackageContext(Context sysCtx) {
        final int myUid = Process.myUid();
        for (final String pkg : CANDIDATE_PKGS) {
            try {
                final Context raw = sysCtx.createPackageContext(pkg, 0);
                if (raw != null && raw.getApplicationInfo() != null &&
                    raw.getApplicationInfo().uid == myUid) {
                    final AttributionSource attr = new AttributionSource.Builder(myUid)
                        .setPackageName(pkg)
                        .build();
                    patchContextImplAttribution(raw, pkg, attr);
                    Context wrapped = new ContextWrapper(raw) {
                        @Override
                        public String getPackageName() {
                            return pkg;
                        }

                        @Override
                        public String getOpPackageName() {
                            return pkg;
                        }

                        @Override
                        public AttributionSource getAttributionSource() {
                            return attr;
                        }
                    };
                    try {
                        Method setOuter =
                            raw.getClass().getDeclaredMethod("setOuterContext", Context.class);
                        setOuter.setAccessible(true);
                        setOuter.invoke(raw, wrapped);
                    } catch (Throwable ignored) {
                    }
                    Log.i(TAG, "bound caller package context: " + pkg + " (uid=" + myUid + ")");
                    return wrapped;
                }
            } catch (Throwable ignored) {
            }
        }
        return sysCtx;
    }

    private static void patchContextImplAttribution(Context raw, String pkg, AttributionSource attr) {
        Class<?> cls = raw.getClass();
        for (String fieldName : new String[] {"mOpPackageName", "mBasePackageName"}) {
            try {
                Field f = cls.getDeclaredField(fieldName);
                f.setAccessible(true);
                f.set(raw, pkg);
            } catch (Throwable ignored) {
            }
        }
        try {
            Field fAttr = cls.getDeclaredField("mAttributionSource");
            fAttr.setAccessible(true);
            fAttr.set(raw, attr);
        } catch (Throwable ignored) {
        }
    }

    private static Object obtainISub() {
        try {
            Class<?> smCls = Class.forName("android.os.ServiceManager");
            Object binder = smCls.getMethod("getService", String.class).invoke(null, "isub");
            if (binder == null) {
                return null;
            }
            Class<?> stubCls = Class.forName("com.android.internal.telephony.ISub$Stub");
            return stubCls.getMethod("asInterface", Class.forName("android.os.IBinder")).invoke(null, binder);
        } catch (Throwable ignored) {
            return null;
        }
    }

    private int resolveActiveSubId() {
        // 直接经 ISub Binder 查询（绕过 app_process 无权限读 cache_key.* 导致 PropertyInvalidatedCache 恒返回 -1）
        Object isub = obtainISub();
        List<Integer> activeIds = new ArrayList<>();
        int defData = -1;
        int defVoice = -1;
        int defSms = -1;

        if (isub != null) {
            Class<?> ic = isub.getClass();
            for (int slot = 0; slot <= 1; slot++) {
                try {
                    int[] slotSubs = (int[]) ic.getMethod("getSubId", int.class).invoke(isub, slot);
                    if (slotSubs != null) {
                        for (int id : slotSubs) {
                            if (id > 0 && !activeIds.contains(id)) {
                                activeIds.add(id);
                            }
                        }
                    }
                } catch (Throwable ignored) {
                }
            }
            if (activeIds.isEmpty()) {
                try {
                    int[] allActive = (int[]) ic.getMethod("getActiveSubIdList", boolean.class).invoke(isub, false);
                    if (allActive != null) {
                        for (int id : allActive) {
                            if (id > 0 && !activeIds.contains(id)) {
                                activeIds.add(id);
                            }
                        }
                    }
                } catch (Throwable ignored) {
                }
            }
            defData = invokeISubGetter(isub, "getDefaultDataSubId");
            defVoice = invokeISubGetter(isub, "getDefaultVoiceSubId");
            defSms = invokeISubGetter(isub, "getDefaultSmsSubId");
        }

        if (!activeIds.isEmpty()) {
            int chosen = activeIds.contains(defData) ? defData : activeIds.get(0);
            if (defData != chosen && isub != null) {
                // 换卡后旧 defaultDataSubId 已不在槽位：自动将当前在槽活跃卡切换为默认数据/语音/短信卡
                invokeISubSetter(isub, "setDefaultDataSubId", chosen);
                if (!activeIds.contains(defVoice)) {
                    invokeISubSetter(isub, "setDefaultVoiceSubId", chosen);
                }
                if (!activeIds.contains(defSms)) {
                    invokeISubSetter(isub, "setDefaultSmsSubId", chosen);
                }
                Log.i(TAG, "auto-promoted active subId=" + chosen + " as default data sub (was " + defData + ")");
            }
            return chosen;
        }

        if (defData > 0) {
            return defData;
        }
        return -1;
    }

    private static int invokeISubGetter(Object isub, String methodName) {
        try {
            Object v = isub.getClass().getMethod(methodName).invoke(isub);
            if (v instanceof Integer) {
                return (Integer) v;
            }
        } catch (Throwable ignored) {
        }
        return -1;
    }

    private static void invokeISubSetter(Object isub, String methodName, int subId) {
        try {
            isub.getClass().getMethod(methodName, int.class).invoke(isub, subId);
        } catch (Throwable t) {
            Log.w(TAG, "ISub." + methodName + "(" + subId + ") failed: " + t.getMessage());
        }
    }

    private static String getSysProp(String key, String defVal) {
        try {
            Class<?> sp = Class.forName("android.os.SystemProperties");
            String v = (String) sp.getMethod("get", String.class, String.class).invoke(null, key, defVal);
            return v != null ? v : defVal;
        } catch (Throwable ignored) {
            return defVal;
        }
    }

    private static boolean setSysProp(String key, String val) {
        try {
            Class<?> sp = Class.forName("android.os.SystemProperties");
            sp.getMethod("set", String.class, String.class).invoke(null, key, val);
            return true;
        } catch (Throwable t) {
            Throwable cause = t.getCause() != null ? t.getCause() : t;
            Log.w(TAG, "SystemProperties.set(" + key + "=" + val + ") failed: " + cause.getMessage());
            return false;
        }
    }

    private static boolean hasClass(String className) {
        try {
            Class.forName(className);
            return true;
        } catch (Throwable ignored) {
            return false;
        }
    }

    private static boolean isHonorOrHuaweiOpKeyRom() {
        if ("true".equalsIgnoreCase(getSysProp("ro.config.delay_setapn", ""))) {
            return true;
        }
        if (!getSysProp("ro.honor.build.display.id", "").isEmpty() ||
            !getSysProp("ro.build.version.magic", "").isEmpty() ||
            !getSysProp("ro.build.version.emui", "").isEmpty()) {
            return true;
        }
        return hasClass("com.hihonor.android.cust.HwCfgFilePolicy")
            || hasClass("hihonor.cust.HwCfgFilePolicy")
            || hasClass("huawei.cust.HwCfgFilePolicy");
    }

    private int resolveSlotIndex(int subId) {
        Object isub = obtainISub();
        if (isub != null) {
            try {
                Object v = isub.getClass().getMethod("getSlotIndex", int.class).invoke(isub, subId);
                if (v instanceof Integer) {
                    int idx = (Integer) v;
                    if (idx >= 0 && idx <= 3) {
                        return idx;
                    }
                }
            } catch (Throwable ignored) {
            }
        }
        try {
            int idx = SubscriptionManager.getSlotIndex(subId);
            if (idx >= 0 && idx <= 3) {
                return idx;
            }
        } catch (Throwable ignored) {
        }
        return 0;
    }

    /**
     * 荣耀 MagicOS / 华为 EMUI 运营商 opkey 与 CarrierConfig 动态对齐：
     * 荣耀 CarrierConfigLoader.isConnectCarrierService 与 TpDatabaseHelperHn/TpProviderHn
     * 强校验 HwCfgFilePolicy.getOpKey(slotId)（底层读 persist.sys.opkey<slot>）；
     * 若为空，CarrierConfigLoader 直接放弃绑定 CarrierConfig（carrier_config_applied_bool=false，
     * 导致 Settings -> APNs 显示“此用户无法使用接入点名称设置”且 DataNetworkController 报
     * DATA_CONFIG_NOT_READY），同时 TpProviderHn 查询与写入丢失 opKey 关联。
     */
    private boolean ensureHonorOpKeyAndCarrierConfig(int subId, String numeric) {
        if (!isHonorOrHuaweiOpKeyRom() || !isValidNumeric(numeric)) {
            return true;
        }
        int slotId = resolveSlotIndex(subId);
        String propKey = "persist.sys.opkey" + slotId;
        String rilPropKey = "ril.hw_sim_opkey" + slotId;
        boolean changedProp = false;
        if (!numeric.equals(getSysProp(propKey, ""))) {
            if (setSysProp(propKey, numeric)) {
                changedProp = true;
            }
        }
        if (!numeric.equals(getSysProp(rilPropKey, ""))) {
            setSysProp(rilPropKey, numeric);
        }

        String cfgKey = slotId + ":" + subId + ":" + numeric;
        if (!changedProp && syncedCarrierConfigs.contains(cfgKey)) {
            return true;
        }

        boolean applied = false;
        try {
            Class<?> smCls = Class.forName("android.os.ServiceManager");
            Object binder = smCls.getMethod("getService", String.class).invoke(null, "carrier_config");
            if (binder != null) {
                Class<?> stubCls = Class.forName("com.android.internal.telephony.ICarrierConfigLoader$Stub");
                Object loader = stubCls.getMethod("asInterface", IBinder.class).invoke(null, binder);
                if (loader != null) {
                    android.os.PersistableBundle bundle = null;
                    try {
                        Method getCfg = loader.getClass().getMethod("getConfigForSubIdWithFeature",
                            int.class, String.class, String.class);
                        bundle = (android.os.PersistableBundle) getCfg.invoke(
                            loader, subId, pkgContext.getPackageName(), null);
                    } catch (Throwable ignored) {
                        try {
                            Method getCfgLegacy = loader.getClass().getMethod("getConfigForSubId",
                                int.class, String.class);
                            bundle = (android.os.PersistableBundle) getCfgLegacy.invoke(
                                loader, subId, pkgContext.getPackageName());
                        } catch (Throwable ignored2) {
                        }
                    }
                    if (bundle != null && bundle.getBoolean("carrier_config_applied_bool", false)) {
                        applied = true;
                    }
                    if (changedProp || !applied) {
                        try {
                            loader.getClass()
                                .getMethod("updateConfigForPhoneId", int.class, String.class)
                                .invoke(loader, slotId, "LOADED");
                        } catch (Throwable t) {
                            try {
                                loader.getClass()
                                    .getMethod("notifyConfigChangedForSubId", int.class)
                                    .invoke(loader, subId);
                            } catch (Throwable ignored) {
                            }
                        }
                        Log.w(TAG, "triggered CarrierConfig reload for Honor/Huawei slot=" + slotId +
                            " subId=" + subId + " opkey=" + numeric + " (wasApplied=" + applied + ")");
                    }
                    if (applied && !changedProp) {
                        syncedCarrierConfigs.add(cfgKey);
                    }
                }
            }
        } catch (Throwable t) {
            Throwable cause = t.getCause() != null ? t.getCause() : t;
            Log.w(TAG, "ensureHonorOpKeyAndCarrierConfig failed: " + cause.getMessage());
        }
        return applied;
    }

    private String resolveSimNumeric(int subId) {
        if (tm != null && subId > 0) {
            try {
                TelephonyManager subTm = tm.createForSubscriptionId(subId);
                if (subTm != null) {
                    String op = subTm.getSimOperator();
                    if (isValidNumeric(op)) {
                        return op.trim();
                    }
                }
            } catch (Throwable ignored) {
            }
            try {
                String op = tm.getSimOperator();
                if (isValidNumeric(op)) {
                    return op.trim();
                }
            } catch (Throwable ignored) {
            }
        }
        String raw = getSysProp("gsm.sim.operator.numeric", "");
        for (String part : raw.split(",")) {
            if (isValidNumeric(part)) {
                return part.trim();
            }
        }
        return "";
    }

    private static boolean isValidNumeric(String s) {
        if (s == null) {
            return false;
        }
        String t = s.trim();
        if (t.length() < 5 || t.length() > 6) {
            return false;
        }
        for (int i = 0; i < t.length(); i++) {
            char c = t.charAt(i);
            if (c < '0' || c > '9') {
                return false;
            }
        }
        return true;
    }

    private static boolean hasApnType(String typeList, String target) {
        if (typeList == null || typeList.trim().isEmpty()) {
            return "default".equalsIgnoreCase(target);
        }
        for (String part : typeList.split(",")) {
            String p = part.trim();
            if ("*".equals(p) || target.equalsIgnoreCase(p)) {
                return true;
            }
        }
        return false;
    }

    private void ensureCarrierApns(int subId) {
        String numeric = resolveSimNumeric(subId);
        if (!isValidNumeric(numeric)) {
            return;
        }
        boolean honorOpKeyRom = isHonorOrHuaweiOpKeyRom();
        boolean ccApplied = ensureHonorOpKeyAndCarrierConfig(subId, numeric);

        String cacheKey = subId + ":" + numeric;
        if (provisionedNumerics.contains(cacheKey)) {
            return;
        }

        // app_process 未在 AMS 注册 ProcessRecord，getContentProvider(null, ...) 在 Android 14+ 会抛
        // SecurityException: null IApplicationThread。进程以 system(1000)/root(0)/shell(2000) 运行时
        // 直接走 getContentProviderExternal，uid=1001 时回退尝试 getContentProvider。
        Object am = null;
        Object provider = null;
        IBinder token = new Binder();
        boolean usedExternal = false;
        AttributionSource attr = pkgContext.getAttributionSource();
        int myUid = Process.myUid();
        try {
            Class<?> amCls = Class.forName("android.app.ActivityManager");
            am = amCls.getMethod("getService").invoke(null);
            Object holder = null;
            if (myUid == 0 || myUid == Process.SYSTEM_UID || myUid == 2000) {
                try {
                    holder = am.getClass()
                        .getMethod("getContentProviderExternal", String.class, int.class, IBinder.class, String.class)
                        .invoke(am, "telephony", 0, token, "*cmd*");
                    usedExternal = (holder != null);
                } catch (Throwable ignored) {
                }
            }
            if (holder == null) {
                try {
                    Method getCp = am.getClass().getMethod(
                        "getContentProvider",
                        Class.forName("android.app.IApplicationThread"),
                        String.class, String.class, int.class, boolean.class);
                    holder = getCp.invoke(am, null, pkgContext.getPackageName(), "telephony", 0, false);
                } catch (Throwable ignored) {
                }
            }
            if (holder == null && !usedExternal) {
                holder = am.getClass()
                    .getMethod("getContentProviderExternal", String.class, int.class, IBinder.class, String.class)
                    .invoke(am, "telephony", 0, token, "*cmd*");
                usedExternal = (holder != null);
            }
            if (holder != null) {
                Field fProv = holder.getClass().getField("provider");
                provider = fProv.get(holder);
            }
        } catch (Throwable t) {
            Throwable cause = t.getCause() != null ? t.getCause() : t;
            Log.w(TAG, "acquire telephony provider failed (try=" + apnRetryCount + "): " + cause.getMessage());
            if (++apnRetryCount >= 6) {
                provisionedNumerics.add(cacheKey);
            }
            return;
        }
        if (provider == null) {
            if (++apnRetryCount >= 6) {
                provisionedNumerics.add(cacheKey);
            }
            return;
        }

        Uri subCarriersUri = (honorOpKeyRom && subId > 0)
            ? Uri.parse("content://telephony/carriers/subId/" + subId)
            : CARRIERS_URI;

        try {
            boolean hasDefault = false;
            boolean hasIms = false;
            long existingDefaultId = -1L;
            Cursor cur = null;
            try {
                Bundle qArgs = new Bundle();
                qArgs.putString("android:query-arg-sql-selection", "numeric=?");
                qArgs.putStringArray("android:query-arg-sql-selection-args", new String[] {numeric});
                Method qMethod = provider.getClass().getMethod(
                    "query", AttributionSource.class, Uri.class, String[].class, Bundle.class,
                    Class.forName("android.os.ICancellationSignal"));
                cur = (Cursor) qMethod.invoke(provider, attr, subCarriersUri,
                    new String[] {"_id", "apn", "type"}, qArgs, null);
                if (cur == null) {
                    return;
                }
                while (cur.moveToNext()) {
                    long rowId = cur.getLong(0);
                    String apn = cur.getString(1);
                    String type = cur.getString(2);
                    if (hasApnType(type, "default")) {
                        hasDefault = true;
                        if (existingDefaultId < 0) {
                            existingDefaultId = rowId;
                        }
                    }
                    if (hasApnType(type, "ims") || "ims".equalsIgnoreCase(apn)) {
                        hasIms = true;
                    }
                }
            } catch (Throwable t) {
                Throwable cause = t.getCause() != null ? t.getCause() : t;
                Log.w(TAG, "query telephony/carriers failed for " + numeric + ": " + cause.getMessage());
                return;
            } finally {
                if (cur != null) {
                    try {
                        cur.close();
                    } catch (Throwable ignored) {
                    }
                }
            }

            if (hasDefault && hasIms) {
                if (ccApplied) {
                    provisionedNumerics.add(cacheKey);
                }
                Log.w(TAG, "APN DB ready for numeric=" + numeric + " subId=" + subId +
                    " (default+ims, ccApplied=" + ccApplied + ")");
                return;
            }

            String mcc = numeric.substring(0, 3);
            String mnc = numeric.substring(3);
            List<PresetApn> presets = loadPresetsFor(mcc, mnc);
            if (presets.isEmpty()) {
                presets.add(new PresetApn("Internet", mcc, mnc, "internet", "default,supl", "IPV4V6", "IPV4V6", null, null, null));
                presets.add(new PresetApn("IMS", mcc, mnc, "ims", "ims", "IPV4V6", "IPV4V6", null, null, null));
            }

            Method insMethod = provider.getClass().getMethod(
                "insert", AttributionSource.class, Uri.class, ContentValues.class, Bundle.class);
            long insertedDefaultId = existingDefaultId;
            int insertedCount = 0;
            for (PresetApn p : presets) {
                boolean isImsRow = hasApnType(p.type, "ims") && !hasApnType(p.type, "default");
                boolean isDefaultRow = hasApnType(p.type, "default");
                if (isImsRow && hasIms) {
                    continue;
                }
                if (!isImsRow && hasDefault) {
                    continue;
                }
                ContentValues cv = new ContentValues();
                cv.put("name", p.carrier);
                cv.put("numeric", numeric);
                cv.put("mcc", mcc);
                cv.put("mnc", mnc);
                cv.put("apn", p.apn);
                cv.put("type", p.type);
                cv.put("protocol", p.protocol);
                cv.put("roaming_protocol", p.roamingProtocol);
                cv.put("carrier_enabled", 1);
                cv.put("current", 1);
                cv.put("edited", 1);
                if (p.mmsc != null && !p.mmsc.isEmpty()) {
                    cv.put("mmsc", p.mmsc);
                }
                if (p.mmsProxy != null && !p.mmsProxy.isEmpty()) {
                    cv.put("mmsproxy", p.mmsProxy);
                }
                if (p.mmsPort != null && !p.mmsPort.isEmpty()) {
                    cv.put("mmsport", p.mmsPort);
                }
                try {
                    Uri res = null;
                    if (honorOpKeyRom && subId > 0) {
                        try {
                            res = (Uri) insMethod.invoke(provider, attr, subCarriersUri, cv, new Bundle());
                        } catch (Throwable ignored) {
                        }
                    }
                    if (res == null) {
                        res = (Uri) insMethod.invoke(provider, attr, CARRIERS_URI, cv, new Bundle());
                    }
                    if (res != null) {
                        insertedCount++;
                        if (isDefaultRow && insertedDefaultId < 0) {
                            insertedDefaultId = ContentUris.parseId(res);
                        }
                    }
                } catch (Throwable t) {
                    Throwable cause = t.getCause() != null ? t.getCause() : t;
                    Log.w(TAG, "insert preset APN " + p.apn + " (" + numeric + ") skipped: " + cause.getMessage());
                }
            }

            if (insertedDefaultId > 0 && subId > 0) {
                try {
                    Method updMethod = provider.getClass().getMethod(
                        "update", AttributionSource.class, Uri.class, ContentValues.class, Bundle.class);
                    Uri prefUri = Uri.parse("content://telephony/carriers/preferapn/subId/" + subId);
                    ContentValues pref = new ContentValues();
                    pref.put("apn_id", insertedDefaultId);
                    updMethod.invoke(provider, attr, prefUri, pref, new Bundle());
                } catch (Throwable ignored) {
                }
            }

            if (insertedCount > 0) {
                try {
                    ContentResolver cr = pkgContext.getContentResolver();
                    if (cr != null) {
                        cr.notifyChange(CARRIERS_URI, null);
                    }
                } catch (Throwable ignored) {
                }
            }

            if (ccApplied && insertedCount > 0) {
                provisionedNumerics.add(cacheKey);
            }
            apnRetryCount = 0;
            Log.w(TAG, "provisioned " + insertedCount + " preset APN(s) for numeric=" + numeric +
                " subId=" + subId + " (hadDefault=" + hasDefault + ", hadIms=" + hasIms +
                ", ccApplied=" + ccApplied + ")");
        } catch (Throwable t) {
            Log.w(TAG, "ensureCarrierApns failed: " + t.getMessage());
        } finally {
            if (usedExternal) {
                try {
                    am.getClass()
                        .getMethod("removeContentProviderExternalAsUser", String.class, IBinder.class, int.class)
                        .invoke(am, "telephony", token, 0);
                } catch (Throwable ignored) {
                }
            }
        }
    }

    private static List<PresetApn> loadPresetsFor(String mcc, String mnc) {
        List<PresetApn> out = new ArrayList<>();
        File f = new File(PRESET_APNS_XML);
        if (!f.isFile() || !f.canRead()) {
            return out;
        }
        FileInputStream fis = null;
        try {
            fis = new FileInputStream(f);
            XmlPullParser xp = Xml.newPullParser();
            xp.setInput(fis, "UTF-8");
            int ev = xp.getEventType();
            while (ev != XmlPullParser.END_DOCUMENT) {
                if (ev == XmlPullParser.START_TAG && "apn".equals(xp.getName())) {
                    String rowMcc = attr(xp, "mcc", "");
                    String rowMnc = attr(xp, "mnc", "");
                    if (mcc.equals(rowMcc) && mnc.equals(rowMnc)) {
                        String proto = attr(xp, "protocol", "IPV4V6").toUpperCase(Locale.ROOT);
                        String rProto = attr(xp, "roaming_protocol", proto).toUpperCase(Locale.ROOT);
                        out.add(new PresetApn(
                            attr(xp, "carrier", "Carrier"),
                            mcc,
                            mnc,
                            attr(xp, "apn", "internet"),
                            attr(xp, "type", "default,supl"),
                            proto,
                            rProto,
                            attr(xp, "mmsc", ""),
                            attr(xp, "mmsproxy", ""),
                            attr(xp, "mmsport", "")
                        ));
                    }
                }
                ev = xp.next();
            }
        } catch (Throwable t) {
            Log.w(TAG, "parse " + PRESET_APNS_XML + " failed: " + t.getMessage());
        } finally {
            if (fis != null) {
                try {
                    fis.close();
                } catch (Throwable ignored) {
                }
            }
        }
        return out;
    }

    private static String attr(XmlPullParser xp, String name, String defVal) {
        String v = xp.getAttributeValue(null, name);
        return (v != null && !v.isEmpty()) ? v : defVal;
    }

    // ==================== 宿主命令通道（FIFO） ====================
    //
    // 宿主侧 device_toggle 经 hvc7 事件通道下发
    //   {"type":"js","script":"cmd.exec(\"…printf … > /data/local/tmp/cdh-netctl.fifo\")"}
    // 由 service_daemon（root/pioneer）写入本 FIFO；本进程以 system(1000) 身份读命令、
    // 用 TelephonyManager / ISub 的隐藏接口执行，结果写 NETCTL_RESULT 供宿主回读。
    // 之所以放在本进程：它已持 MODIFY_PHONE_STATE、已有 ISub 反射与包上下文伪装，
    // 且常驻，不需要每次 adb push dex。

    private void startNetCtl() {
        Thread t = new Thread(this::netCtlLoop, "cph-netctl");
        t.setDaemon(true);
        t.start();
    }

    private void netCtlLoop() {
        while (true) {
            ensureNetCtlFifo();
            BufferedReader reader = null;
            try {
                // FIFO 没有写端时 open 会阻塞，正好作为待命；写入端（宿主）一开就继续。
                reader = new BufferedReader(
                    new InputStreamReader(new FileInputStream(NETCTL_FIFO), StandardCharsets.UTF_8));
                String line;
                while ((line = reader.readLine()) != null) {
                    line = line.trim();
                    if (!line.isEmpty()) {
                        handleNetCtlLine(line);
                    }
                }
            } catch (Throwable t) {
                Log.w(TAG, "netctl fifo read failed: " + t.getMessage());
            } finally {
                if (reader != null) {
                    try {
                        reader.close();
                    } catch (Throwable ignored) {
                    }
                }
            }
            sleepQuietly(1000L);
        }
    }

    private static void ensureNetCtlFifo() {
        File f = new File(NETCTL_FIFO);
        if (f.exists()) {
            return;
        }
        try {
            Os.mkfifo(NETCTL_FIFO, 0666);
        } catch (ErrnoException e) {
            if (e.errno != OsConstants.EEXIST) {
                Log.w(TAG, "mkfifo " + NETCTL_FIFO + " failed: " + e.getMessage());
                return;
            }
        }
        try {
            Os.chmod(NETCTL_FIFO, 0666);
        } catch (Throwable ignored) {
        }
    }

    private void handleNetCtlLine(String line) {
        boolean ok = false;
        String msg;
        try {
            String[] parts = line.split("\\s+");
            switch (parts[0]) {
                case "ping":
                    ok = true;
                    msg = "pong";
                    break;
                case "data": {
                    if (parts.length < 2) {
                        throw new IllegalArgumentException("data 需要 on|off");
                    }
                    boolean enabled = parseSwitch(parts[1]);
                    setMobileData(enabled);
                    ok = true;
                    msg = "data " + (enabled ? "on" : "off");
                    break;
                }
                case "sim": {
                    if (parts.length < 3) {
                        throw new IllegalArgumentException("sim 需要 <slot> on|off");
                    }
                    int slot = Integer.parseInt(parts[1]);
                    boolean enabled = parseSwitch(parts[2]);
                    setSimEnabled(slot, enabled);
                    ok = true;
                    msg = "sim " + slot + " " + (enabled ? "on" : "off");
                    break;
                }
                default:
                    throw new IllegalArgumentException("未知命令: " + parts[0]);
            }
        } catch (Throwable t) {
            Throwable cause = t.getCause() != null ? t.getCause() : t;
            msg = cause.toString();
            Log.w(TAG, "netctl " + line + " failed: " + msg);
        }
        writeNetCtlResult(ok, line, msg);
        if (ok) {
            // SIM/数据状态变化后尽快重跑一次对账（APN / IMS 承载网请求）。
            handler.postDelayed(this::reconcile, 500L);
        }
    }

    private static boolean parseSwitch(String v) {
        String s = v.toLowerCase(Locale.ROOT);
        return "on".equals(s) || "1".equals(s) || "true".equals(s) || "enable".equals(s);
    }

    private void setMobileData(boolean enabled) throws Exception {
        int subId = resolveActiveSubId();
        String pkg = pkgContext.getPackageName();
        // 观测到的口径：svc 以 system 身份执行会 255 退出（空输出），
        // TelephonyManager 的隐藏投影会“成功返回但不生效”；
        // 因此直接走 ITelephony.Stub.asInterface(ServiceManager.getService("phone"))。
        boolean invoked = false;
        Throwable first = null;
        try {
            IBinder b = (IBinder) Class.forName("android.os.ServiceManager")
                .getMethod("getService", String.class)
                .invoke(null, "phone");
            Object itel = Class.forName("com.android.internal.telephony.ITelephony$Stub")
                .getMethod("asInterface", IBinder.class)
                .invoke(null, b);
            Method m = itel.getClass().getMethod(
                "setDataEnabledForReason", int.class, int.class, boolean.class, String.class);
            m.invoke(itel, subId, DATA_ENABLED_REASON_USER, enabled, pkg);
            invoked = true;
            Log.i(TAG, "ITelephony.setDataEnabledForReason subId=" + subId + " enabled=" + enabled);
        } catch (Throwable t) {
            first = t;
            Log.w(TAG, "ITelephony 调用失败: " + t);
        }
        if (!invoked) {
            // 兜底：TelephonyManager 的两参 SystemApi 投影
            try {
                Method m = tm.getClass().getDeclaredMethod(
                    "setDataEnabledForReason", int.class, boolean.class);
                m.setAccessible(true);
                m.invoke(tm, DATA_ENABLED_REASON_USER, enabled);
                invoked = true;
            } catch (Throwable t) {
                throw new IllegalStateException("设置移动数据失败: " + first + " / " + t);
            }
        }
        // 回读真实状态（mDataEnabled 由 TelephonyRegistry 暴露，取不到就跳过）。
        try {
            Boolean now = (Boolean) tm.getClass().getMethod("isDataEnabled").invoke(tm);
            Log.i(TAG, "isDataEnabled -> " + now + "（期望 " + enabled + "）");
        } catch (Throwable ignored) {
        }
    }

    private void setSimEnabled(int slot, boolean enabled) throws Exception {
        Object isub = obtainISub();
        if (isub == null) {
            throw new IllegalStateException("isub 服务不可用");
        }
        int subId = -1;
        Class<?> ic = isub.getClass();
        try {
            Object v = ic.getMethod("getSubId", int.class).invoke(isub, slot);
            if (v instanceof int[]) {
                int[] arr = (int[]) v;
                if (arr.length > 0) {
                    subId = arr[0];
                }
            } else if (v instanceof Integer) {
                subId = (Integer) v;
            }
        } catch (Throwable ignored) {
        }
        if (subId <= 0) {
            try {
                // SubscriptionManager.getSubId(int) 是隐藏 API，走公开的订阅列表按槽位匹配。
                List<SubscriptionInfo> subs = sm != null ? sm.getActiveSubscriptionInfoList() : null;
                if (subs != null) {
                    for (SubscriptionInfo si : subs) {
                        if (si.getSimSlotIndex() == slot) {
                            subId = si.getSubscriptionId();
                            break;
                        }
                    }
                }
            } catch (Throwable ignored) {
            }
        }
        if (subId <= 0) {
            // 停用后该卡不再出现在活动订阅里，slot→subId 只能靠停用时缓存下来的值。
            subId = readCachedSubId(slot);
        }
        if (subId <= 0) {
            throw new IllegalStateException("slot " + slot + " 没有订阅");
        }
        ic.getMethod("setUiccApplicationsEnabled", boolean.class, int.class)
            .invoke(isub, enabled, subId);
        // 无论启停都刷新缓存：停用后下一次启用要靠它。
        writeCachedSubId(slot, subId);
        Log.i(TAG, "setUiccApplicationsEnabled slot=" + slot + " subId=" + subId + " enabled=" + enabled);
    }

    private static String subIdCachePath(int slot) {
        return NETCTL_DIR + "/cdh-netctl.subid." + slot;
    }

    private static int readCachedSubId(int slot) {
        File f = new File(subIdCachePath(slot));
        if (!f.exists()) {
            return -1;
        }
        try (BufferedReader r = new BufferedReader(
            new InputStreamReader(new FileInputStream(f), StandardCharsets.UTF_8))) {
            String line = r.readLine();
            if (line != null) {
                return Integer.parseInt(line.trim());
            }
        } catch (Throwable ignored) {
        }
        return -1;
    }

    private static void writeCachedSubId(int slot, int subId) {
        Writer w = null;
        try {
            w = new OutputStreamWriter(
                new FileOutputStream(subIdCachePath(slot)), StandardCharsets.UTF_8);
            w.write(Integer.toString(subId));
            w.flush();
            try {
                Os.chmod(subIdCachePath(slot), 0666);
            } catch (Throwable ignored) {
            }
        } catch (Throwable t) {
            Log.w(TAG, "write subId cache failed: " + t.getMessage());
        } finally {
            if (w != null) {
                try {
                    w.close();
                } catch (Throwable ignored) {
                }
            }
        }
    }

    private static void writeNetCtlResult(boolean ok, String cmd, String msg) {
        String json = "{\"ok\":" + ok
            + ",\"cmd\":\"" + jsonEscape(cmd) + "\""
            + ",\"msg\":\"" + jsonEscape(msg) + "\""
            + ",\"time\":" + (System.currentTimeMillis() / 1000L) + "}\n";
        Writer w = null;
        try {
            w = new OutputStreamWriter(new FileOutputStream(NETCTL_RESULT), StandardCharsets.UTF_8);
            w.write(json);
            w.flush();
            try {
                Os.chmod(NETCTL_RESULT, 0666);
            } catch (Throwable ignored) {
            }
        } catch (Throwable t) {
            Log.w(TAG, "write " + NETCTL_RESULT + " failed: " + t.getMessage());
        } finally {
            if (w != null) {
                try {
                    w.close();
                } catch (Throwable ignored) {
                }
            }
        }
    }

    private static String jsonEscape(String s) {
        if (s == null) {
            return "";
        }
        StringBuilder sb = new StringBuilder(s.length() + 8);
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"':
                    sb.append("\\\"");
                    break;
                case '\\':
                    sb.append("\\\\");
                    break;
                case '\n':
                    sb.append("\\n");
                    break;
                case '\r':
                    sb.append("\\r");
                    break;
                case '\t':
                    sb.append("\\t");
                    break;
                default:
                    if (c < 0x20) {
                        sb.append(String.format(Locale.ROOT, "\\u%04x", (int) c));
                    } else {
                        sb.append(c);
                    }
            }
        }
        return sb.toString();
    }

    private static void sleepQuietly(long ms) {
        try {
            Thread.sleep(ms);
        } catch (InterruptedException ignored) {
            Thread.currentThread().interrupt();
        }
    }

    private void reconcile() {
        long nextDelayMs = 5000L;
        try {
            int subId = resolveActiveSubId();
            if (subId <= 0) {
                if (activeCallback != null) {
                    safeUnregister(activeCallback);
                    activeCallback = null;
                    activeSubId = -1;
                    imsConnected = false;
                }
                handler.postDelayed(this::reconcile, 3000L);
                return;
            }

            ensureCarrierApns(subId);

            if (activeCallback == null && hasExternalImsNetwork()) {
                handler.postDelayed(this::reconcile, 30000L);
                return;
            }

            if (activeCallback == null || activeSubId != subId) {
                if (activeCallback != null) {
                    safeUnregister(activeCallback);
                }
                final int targetSub = subId;
                ConnectivityManager.NetworkCallback cb =
                    new ConnectivityManager.NetworkCallback() {
                        @Override
                        public void onAvailable(Network network) {
                            imsConnected = true;
                            Log.i(TAG, "IMS network connected on subId=" + targetSub + ": " + network);
                        }

                        @Override
                        public void onLost(Network network) {
                            imsConnected = false;
                            Log.i(TAG, "IMS network lost on subId=" + targetSub + ": " + network);
                        }
                    };
                NetworkSpecifier spec = new TelephonyNetworkSpecifier.Builder()
                    .setSubscriptionId(targetSub)
                    .build();
                NetworkRequest req = new NetworkRequest.Builder()
                    .addTransportType(NetworkCapabilities.TRANSPORT_CELLULAR)
                    .addCapability(NetworkCapabilities.NET_CAPABILITY_IMS)
                    .removeCapability(NetworkCapabilities.NET_CAPABILITY_NOT_RESTRICTED)
                    .setNetworkSpecifier(spec)
                    .build();
                cm.requestNetwork(req, cb);
                activeCallback = cb;
                activeSubId = targetSub;
                Log.i(TAG, "requested IMS cellular PDN for subId=" + targetSub +
                    " via pkg=" + pkgContext.getPackageName());
            }
            nextDelayMs = imsConnected ? 30000L : 5000L;
        } catch (Throwable t) {
            Log.w(TAG, "reconcile failed: " + t.getMessage());
        }
        handler.postDelayed(this::reconcile, nextDelayMs);
    }

    private boolean hasExternalImsNetwork() {
        try {
            Network[] nets = cm.getAllNetworks();
            if (nets == null) {
                return false;
            }
            for (Network n : nets) {
                NetworkCapabilities nc = cm.getNetworkCapabilities(n);
                if (nc != null &&
                    nc.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR) &&
                    nc.hasCapability(NetworkCapabilities.NET_CAPABILITY_IMS)) {
                    return true;
                }
            }
        } catch (Throwable ignored) {
        }
        return false;
    }

    private void safeUnregister(ConnectivityManager.NetworkCallback cb) {
        try {
            cm.unregisterNetworkCallback(cb);
        } catch (Throwable ignored) {
        }
    }
}

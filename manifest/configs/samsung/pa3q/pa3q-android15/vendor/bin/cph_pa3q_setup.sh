#!/system/bin/sh
# CDH setup for Samsung Galaxy S25 Ultra (samsung/pa3q):
# 1. zram 分支：激活 6 GiB zram0；
# 2. oobe 分支：幂等绕过 SecSetupWizard 开机条款页并收起首次插卡自动弹出的 SimCardMgrActivity，直达主桌面。
MODE="${1:-all}"

if [ "$MODE" = "zram" ] || [ "$MODE" = "all" ]; then
    if ! grep -q '/dev/block/zram0' /proc/swaps 2>/dev/null; then
        if [ -b /dev/block/zram0 ] && [ -w /sys/block/zram0/disksize ]; then
            echo 6442450944 > /sys/block/zram0/disksize 2>/dev/null || true
            mkswap /dev/block/zram0 >/dev/null 2>&1 || true
            swapon -p 10 /dev/block/zram0 >/dev/null 2>&1 || true
        fi
    fi
fi

if [ "$MODE" = "oobe" ] || [ "$MODE" = "all" ]; then
    STAMP=/data/vendor/.cdh_pa3q_oobe_v2
    if [ ! -f "$STAMP" ]; then
        for _ in 1 2 3 4 5 6 7 8 9 10; do
            settings put global device_provisioned 1 >/dev/null 2>&1 || true
            settings put secure user_setup_complete 1 >/dev/null 2>&1 || true
            pm disable com.sec.android.app.SecSetupWizard >/dev/null 2>&1 || true
            pm disable com.google.android.setupwizard >/dev/null 2>&1 || true
            pm disable com.samsung.android.rubin.app >/dev/null 2>&1 || true
            if [ "$(settings get secure user_setup_complete 2>/dev/null)" = "1" ]; then
                touch "$STAMP" 2>/dev/null || true
                break
            fi
            sleep 1
        done
    fi

    STAMP_HOME=/data/vendor/.cdh_pa3q_home_v1
    if [ ! -f "$STAMP_HOME" ]; then
        while [ "$(getprop sys.boot_completed)" != "1" ]; do
            sleep 1
        done
        for _ in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
            if dumpsys window 2>/dev/null | grep -q "SimCardMgrActivity"; then
                am start -a android.intent.action.MAIN -c android.intent.category.HOME >/dev/null 2>&1 || true
                touch "$STAMP_HOME" 2>/dev/null || true
                break
            fi
            sleep 2
        done
        touch "$STAMP_HOME" 2>/dev/null || true
    fi
fi
exit 0

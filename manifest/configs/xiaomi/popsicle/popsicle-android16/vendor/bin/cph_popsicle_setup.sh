#!/system/bin/sh
# Xiaomi 17 Pro Max (xiaomi/popsicle) 开机初始化：
# 1. zram 阶段：统一配置 6 GiB lz4 zram0
# 2. oobe 阶段：跳过 HyperOS 3/4 OOBE 引导、拉起桌面并启用蓝牙/NFC/Wi-Fi/蜂窝数据

setup_zram() {
    TARGET=6442450944
    CUR=$(cat /sys/block/zram0/disksize 2>/dev/null)
    if [ "$CUR" = "$TARGET" ] && grep -q '/dev/block/zram0' /proc/swaps 2>/dev/null; then
        return 0
    fi
    if [ -b /dev/block/zram0 ]; then
        swapoff /dev/block/zram0 2>/dev/null || true
        echo 1 > /sys/block/zram0/reset 2>/dev/null || true
        echo lz4 > /sys/block/zram0/comp_algorithm 2>/dev/null || true
        echo "$TARGET" > /sys/block/zram0/disksize 2>/dev/null || true
        mkswap /dev/block/zram0 2>/dev/null || true
        swapon /dev/block/zram0 2>/dev/null || true
    fi
}

setup_oobe() {
    settings put global device_provisioned 1 2>/dev/null || true
    settings put secure user_setup_complete 1 2>/dev/null || true
    settings put secure tv_user_setup_complete 1 2>/dev/null || true

    for pkg in com.android.provision com.miui.provision com.google.android.setupwizard; do
        pm disable-user --user 0 "$pkg" 2>/dev/null || true
    done

    # 若前台停留在 provision，强制拉起 HyperOS 桌面
    FOCUS=$(dumpsys window 2>/dev/null | grep -m1 'mCurrentFocus')
    case "$FOCUS" in
        *provision*|*setupwizard*)
            am start -a android.intent.action.MAIN -c android.intent.category.HOME 2>/dev/null || true
            ;;
    esac

    # 启用无线与近场硬件（幂等；boot_completed 初期蓝牙管理器可能尚未就绪，延迟复查一次）
    svc wifi enable 2>/dev/null || true
    svc data enable 2>/dev/null || true
    svc nfc enable 2>/dev/null || true
    cmd bluetooth_manager enable 2>/dev/null || true
    sleep 12
    cmd bluetooth_manager enable 2>/dev/null || true
    svc nfc enable 2>/dev/null || true
}

case "$1" in
    zram)
        setup_zram
        ;;
    oobe)
        setup_zram
        setup_oobe
        ;;
    *)
        setup_zram
        setup_oobe
        ;;
esac
exit 0

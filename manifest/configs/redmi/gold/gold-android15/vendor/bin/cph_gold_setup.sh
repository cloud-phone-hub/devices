#!/system/bin/sh
# CDH setup for Redmi Note 13 5G (redmi/gold):
# 1. 确保 6 GiB zram0 已激活；
# 2. 放通 HyperOS ADB input 注入并幂等开启蓝牙。
if ! grep -q '/dev/block/zram0' /proc/swaps 2>/dev/null; then
    if [ -b /dev/block/zram0 ] && [ -w /sys/block/zram0/disksize ]; then
        echo 6442450944 > /sys/block/zram0/disksize 2>/dev/null || true
        mkswap /dev/block/zram0 >/dev/null 2>&1 || true
        swapon -p 10 /dev/block/zram0 >/dev/null 2>&1 || true
    fi
fi

setprop persist.security.adbinput 1 2>/dev/null || true

if [ "$(getprop sys.boot_completed)" = "1" ]; then
    STAMP=/data/vendor/.cdh_gold_bt_v1
    if [ ! -f "$STAMP" ]; then
        # 首启第一次开启蓝牙会触发 com.android.bluetooth 动态启用子组件，
        # 约 4s 后系统收到 PACKAGE_CHANGED 将蓝牙关闭一次；故等 8s 后二次确认并重开。
        cmd bluetooth_manager enable >/dev/null 2>&1 || true
        sleep 8
        i=0
        while [ "$i" -lt 15 ]; do
            BT_OK=$(dumpsys bluetooth_manager 2>/dev/null | grep -c 'state: ON')
            if [ "$BT_OK" -ge 1 ]; then
                sleep 3
                BT_OK2=$(dumpsys bluetooth_manager 2>/dev/null | grep -c 'state: ON')
                if [ "$BT_OK2" -ge 1 ]; then
                    touch "$STAMP" 2>/dev/null || true
                    break
                fi
            fi
            cmd bluetooth_manager enable >/dev/null 2>&1 || true
            sleep 2
            i=$((i + 1))
        done
    fi
fi
exit 0

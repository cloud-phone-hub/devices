#!/system/bin/sh
# CDH setup for REDMAGIC 11 Pro (NX809J):
# 1. 激活 6 GiB zram0 交换分区；
# 2. 启用 com.android.nfc 并开启 NFC / Bluetooth。
if ! grep -q '/dev/block/zram0' /proc/swaps 2>/dev/null; then
    if [ -b /dev/block/zram0 ] && [ -w /sys/block/zram0/disksize ]; then
        echo 6442450944 > /sys/block/zram0/disksize 2>/dev/null || true
        mkswap /dev/block/zram0 >/dev/null 2>&1 || true
        swapon -p 10 /dev/block/zram0 >/dev/null 2>&1 || true
    fi
fi

if [ "$(getprop sys.boot_completed)" = "1" ]; then
    STAMP=/data/vendor/nfc/.cdh_nx809j_conn_v1
    pm enable com.android.nfc >/dev/null 2>&1 || true
    if [ ! -f "$STAMP" ]; then
        i=0
        while [ "$i" -lt 15 ]; do
            svc nfc enable >/dev/null 2>&1 || true
            cmd bluetooth_manager enable >/dev/null 2>&1 || true
            NFC_OK=$(dumpsys nfc 2>/dev/null | grep -c 'mState=on')
            BT_OK=$(dumpsys bluetooth_manager 2>/dev/null | grep -c 'state: ON')
            if [ "$NFC_OK" -ge 1 ] && [ "$BT_OK" -ge 1 ]; then
                touch "$STAMP" 2>/dev/null || true
                break
            fi
            sleep 1
            i=$((i + 1))
        done
    fi
fi
exit 0

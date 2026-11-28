#!/system/bin/sh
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
    STAMP=/data/vendor/.cdh_max10_oobe_v1
    if [ ! -f "$STAMP" ]; then
        for _ in 1 2 3 4 5 6 7 8 9 10; do
            settings put global device_provisioned 1 >/dev/null 2>&1 || true
            settings put secure user_setup_complete 1 >/dev/null 2>&1 || true
            pm disable com.google.android.setupwizard >/dev/null 2>&1 || true
            pm disable com.android.aftersaleservice >/dev/null 2>&1 || true
            if [ "$(settings get secure user_setup_complete 2>/dev/null)" = "1" ]; then
                touch "$STAMP" 2>/dev/null || true
                break
            fi
            sleep 1
        done
    fi
    for _ in $(seq 1 40); do
        if [ "$(getprop sys.boot_completed 2>/dev/null)" = "1" ]; then
            sleep 6
            cmd bluetooth_manager enable >/dev/null 2>&1 || true
            break
        fi
        sleep 1
    done
fi
exit 0

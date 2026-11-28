#!/system/bin/sh
MODE="${1:-all}"
if [ "$MODE" = "zram" ] || [ "$MODE" = "all" ]; then
    if ! grep -q '/dev/block/zram0' /proc/swaps 2>/dev/null; then
        if [ -b /dev/block/zram0 ] && [ -w /sys/block/zram0/disksize ]; then
            echo lz4 > /sys/block/zram0/comp_algorithm 2>/dev/null || true
            echo 6442450944 > /sys/block/zram0/disksize 2>/dev/null || true
            mkswap /dev/block/zram0 >/dev/null 2>&1 || true
            swapon -p 10 /dev/block/zram0 >/dev/null 2>&1 || true
        fi
    fi
fi
if [ "$MODE" = "oobe" ] || [ "$MODE" = "all" ]; then
    STAMP=/data/vendor/.cdh_gq5011af1_oobe_v1
    if [ ! -f "$STAMP" ]; then
        for _ in 1 2 3 4 5 6 7 8 9 10; do
            settings put global device_provisioned 1 >/dev/null 2>&1 || true
            settings put secure user_setup_complete 1 >/dev/null 2>&1 || true
            settings put global bluetooth_on 1 >/dev/null 2>&1 || true
            svc bluetooth enable >/dev/null 2>&1 || true
            svc data enable >/dev/null 2>&1 || true
            pm disable-user --user 0 com.google.android.setupwizard >/dev/null 2>&1 || true
            if [ "$(settings get secure user_setup_complete 2>/dev/null)" = "1" ]; then
                touch "$STAMP" 2>/dev/null || true
                break
            fi
            sleep 1
        done
    fi
fi
if [ "$MODE" = "bt" ]; then
    for _ in 1 2 3; do
        sleep 8
        settings put global bluetooth_on 1 >/dev/null 2>&1 || true
        svc bluetooth enable >/dev/null 2>&1 || true
        cmd bluetooth_manager enable >/dev/null 2>&1 || true
        svc data enable >/dev/null 2>&1 || true
    done
fi
exit 0

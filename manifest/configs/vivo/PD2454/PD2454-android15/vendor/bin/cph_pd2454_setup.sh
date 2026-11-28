#!/system/bin/sh
MODE="${1:-all}"
if [ "$MODE" = "zram" ] || [ "$MODE" = "all" ]; then
    if [ -f /factory/preconfig.xml ] && [ ! -f /data/preload/.cdh_synced ]; then
        mkdir -p /data/preload
        for item in /factory/*; do
            base="${item##*/}"
            [ "$base" = "lost+found" ] && continue
            cp -a "$item" /data/preload/ 2>/dev/null || true
        done
        chown -R system:system /data/preload 2>/dev/null || true
        chmod 0755 /data/preload 2>/dev/null || true
        chcon -R u:object_r:apk_data_file:s0 /data/preload 2>/dev/null || true
        if [ -d /data/preload/config ]; then
            chcon -R u:object_r:yzfswj_data_file:s0 /data/preload/config 2>/dev/null || true
        fi
        touch /data/preload/.cdh_synced 2>/dev/null || true
        mkdir -p /data/yzfswj
        chown system:system /data/yzfswj
        chmod 0771 /data/yzfswj
        ln -sfn /data/preload/config /data/yzfswj/another 2>/dev/null || true
    fi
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
    STAMP=/data/vendor/.cdh_pd2454_oobe_v2
    if [ ! -f "$STAMP" ]; then
        for _ in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
            settings put global device_provisioned 1 >/dev/null 2>&1 || true
            settings put secure user_setup_complete 1 >/dev/null 2>&1 || true
            settings put global bluetooth_on 1 >/dev/null 2>&1 || true
            cmd bluetooth_manager enable >/dev/null 2>&1 || true
            svc nfc enable >/dev/null 2>&1 || true
            svc data enable >/dev/null 2>&1 || true
            pm disable-user --user 0 com.vivo.setupwizard >/dev/null 2>&1 || true
            pm disable-user --user 0 com.google.android.setupwizard >/dev/null 2>&1 || true
            pm disable-user --user 0 com.vivo.vivo3rdalgoservice >/dev/null 2>&1 || true
            if pm list packages -d 2>/dev/null | grep -q 'com.vivo.setupwizard' && \
               [ "$(settings get secure user_setup_complete 2>/dev/null)" = "1" ]; then
                am start -a android.intent.action.MAIN -c android.intent.category.HOME >/dev/null 2>&1 || true
                touch "$STAMP" 2>/dev/null || true
                break
            fi
            sleep 2
        done
    else
        pm disable-user --user 0 com.vivo.vivo3rdalgoservice >/dev/null 2>&1 || true
    fi
fi
if [ "$MODE" = "bt" ]; then
    for _ in 1 2 3 4; do
        sleep 5
        settings put global device_provisioned 1 >/dev/null 2>&1 || true
        settings put secure user_setup_complete 1 >/dev/null 2>&1 || true
        settings put global bluetooth_on 1 >/dev/null 2>&1 || true
        pm disable-user --user 0 com.vivo.setupwizard >/dev/null 2>&1 || true
        pm disable-user --user 0 com.google.android.setupwizard >/dev/null 2>&1 || true
        pm disable-user --user 0 com.vivo.vivo3rdalgoservice >/dev/null 2>&1 || true
        cmd bluetooth_manager enable >/dev/null 2>&1 || true
        svc nfc enable >/dev/null 2>&1 || true
        svc data enable >/dev/null 2>&1 || true
    done
    am start -a android.intent.action.MAIN -c android.intent.category.HOME >/dev/null 2>&1 || true
fi
exit 0

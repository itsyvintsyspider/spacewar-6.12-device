#! /vendor/bin/sh
# Device boot defaults: the WALT-less scheduler setup and the first-boot animation scale.

read walt_off < /sys/module/sched_walt/parameters/disable
if [ "$walt_off" = Y ]; then
    # Ease the RT util floor, keep the foreground app on an idle CPU and cap background work at half speed
    echo 4 > /proc/sys/kernel/sched_pelt_multiplier
    echo 256 > /proc/sys/kernel/sched_util_clamp_min_rt_default
    echo 1 > /dev/cpuctl/top-app/cpu.uclamp.latency_sensitive
    echo 50 > /dev/cpuctl/background/cpu.uclamp.max
    echo 50 > /dev/cpuctl/system-background/cpu.uclamp.max

    # Reflex is schedutil plus a measured fast path for rising load
    for policy in policy0 policy4 policy7; do
        gov=/sys/devices/system/cpu/cpufreq/$policy
        case "$(cat $gov/scaling_available_governors)" in
            *reflex*)
                echo reflex > $gov/scaling_governor
                echo 500 > $gov/reflex/latency_weight ;;
        esac
    done
fi

# Seed the animation scales once; later changes by the user stay
for scale in window_animation_scale transition_animation_scale animator_duration_scale; do
    if [ "$(/system/bin/settings get global $scale)" = null ]; then
        /system/bin/settings put global $scale 0.91
    fi
done

#!/bin/sh
# Offline candidate: bounded ordinary sensor diagnostics; does not change settings.
set -u
printf '=== S10 native IIO sensor diagnostic ===\n'
for iio in /sys/bus/iio/devices/iio:device*; do
    [ -d "$iio" ] || continue
    printf '\nDevice: %s\n' "$iio"
    for item in name in_accel_x_raw in_accel_y_raw in_accel_z_raw in_accel_scale sampling_frequency in_accel_sampling_frequency in_accel_mount_matrix buffer/enable; do
        [ -r "$iio/$item" ] || continue
        printf '%s: ' "$item"
        timeout 2s cat "$iio/$item" 2>/dev/null || printf 'unavailable\n'
    done
done
printf '\n=== SensorProxy ===\n'
if command -v busctl >/dev/null 2>&1; then
    for property in HasAccelerometer AccelerometerOrientation; do
        timeout 4s busctl --system get-property net.hadess.SensorProxy /net/hadess/SensorProxy net.hadess.SensorProxy "$property" 2>&1 || true
    done
fi
printf '\n=== Orientation events (8-second standard claim) ===\n'
if command -v monitor-sensor >/dev/null 2>&1; then
    timeout 8s monitor-sensor 2>&1 || true
else
    printf 'monitor-sensor not installed\n'
fi
printf '\n=== Kernel sensor-only log ===\n'
if command -v journalctl >/dev/null 2>&1; then
    timeout 5s journalctl -k -b --no-pager -g 'bcm4773|sensorhub|lsm6dso|usi16|109700' 2>&1 || true
fi
printf '\n=== Sensor diagnostic complete ===\n'

# Checkpoint 1700 (build logs 77/78)

The exact recovered original diagnostic bitmap font and layout source is stored once at [components/visual-layout-checkpoint-1700](../../components/visual-layout-checkpoint-1700/README.md), with verified SHA-256 and independent restoration test. This is a partial checkpoint and not complete source for either build. Other mixed-source archive components remain under review.

## Additional recovered isolated source

All archived files below were restored byte-for-byte, with their original host tests and archive-member provenance in [isolated-source-files-1700.csv](../isolated-source-files-1700.csv). No new build or test run is claimed.

- [Battery data contract](battery-contract/battery_provider.c), [header](battery-contract/battery_provider.h), [test](battery-contract/test_battery.c): ACPI battery data validation and notification decisions, no hardware I/O; no fabricated sample.
- [Charger-boot argument parser](telemetry/boot_reason.c), [header](telemetry/boot_reason.h), [test](telemetry/test_boot_reason.c), [telemetry cache](telemetry/telemetry_cache.h), [text formatting](telemetry/telemetry_text.h), [test](telemetry/test_cache.c).
- [Windows power plan policy](windows-power-plan/plan.c), [header](windows-power-plan/plan.h), [test](windows-power-plan/test_plan.c): abstract standard OS power plan interface, not hardware clock or voltage programming.
- [GNSS/BBD receive framing](gnss-framing/bbd_rx.c), [header](gnss-framing/bbd_rx.h), [test](gnss-framing/test_bbd_rx.c): independent bounded byte-stream receive parser, no SPI/power/ACK transmission. Original comment acknowledges GPL LineageOS Exynos9820 `bbd_rpc_lh.c` transport-format reference; see [upstream](../../UPSTREAM.md). Not a GNSS fix provider.
- [Updated trace ring](trace-capacity/bounded_trace_ring.c), [header](trace-capacity/bounded_trace_ring.h), [test](trace-capacity/test_capacity.c): later bounded newest-record serialization; earlier exact version stored at [DIAG31](../diag31-source/README.md).

The archived candidate checkpoint also has identical copies of 12 of these source files; deduplicated by actual SHA-256. Two earlier trace files match DIAG31. No source entry is asserted to be compiled into a particular numbered build merely because the checkpoint contains its logs.

## Final isolated-source additions

- [Charge status classification](charge-status/charge_evidence.h), [smoke](charge-status/charge_smoke.c), [test](charge-status/test_charge.c): passive classification of supplied status bytes; no controller reads or writes and no AFC/PD or forced VBUS action. [Telemetry smoke](telemetry/cache_smoke.c) also preserved.
- [Windows power plan CLI](windows-power-plan/winmain.c): standard documented Windows power policy calls; no hardware voltage or frequency control.
- [Sensor data parser](sensor-data/sensor_backend.c), [header](sensor-data/sensor_backend.h), [test](sensor-data/test_sensor.c), [joined BBD test](sensor-data/test_sensor_bbd.c): bounded parsed sensor data and discovery metadata, no SPI or power implementation; the joined historical test keeps its original relative include referring to the archived GNSS/BBD source, which is now stored canonically in [gnss-framing](gnss-framing/bbd_rx.h). Its include path is not changed in this historical snapshot.
- [Display mode math](display-mode/dp_mode.c), [test](display-mode/test_dp_mode.c): EDID timing and bandwidth selection from provided data, no AUX exchange, lane switching, hardware writes or forced CC negotiation.

[Final isolated-source manifest](../isolated-source-files-final.csv) lists 22 checked original entries, 11 exact source files stored once. No new test execution is claimed.

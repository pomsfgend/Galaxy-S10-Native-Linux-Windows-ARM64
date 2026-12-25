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

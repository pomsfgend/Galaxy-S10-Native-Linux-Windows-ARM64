# DIAG31 original source subset

DIAG31 is a diagnostic release name, not dashboard build number 31. These files are exact bytes from the preserved DIAG31 source worktree, checked against its original `SOURCE_FILES.sha256` manifest and verified after staging. Archive name `G973F-DIAG31-source.tar.zst`; original archive SHA-256 `97d11bf107e0ffc3002f4dd72bdb1b9b9860252c0da76cfe29002e264c9a4db0`.

## Files

- [Settings menu state machine](settings_menu.c) and [header](settings_menu.h), pure menu navigation and explicit confirmation state; no action implementation, no reset command.
- [Russian menu layout/drawing](ru_menu.c), [header](ru_menu.h), [generated DejaVu Sans atlas](ru_font_data.h) and [original font license/notice](RU_FONT_LICENSE.txt). The atlas is a generated bitmap data header; original DejaVu/Bitstream notices are preserved unchanged. No proprietary font.
- [Record ring](bounded_trace_ring.c) and [header](bounded_trace_ring.h), bounded serialization and validation; its optional file backend is an abstract interface with explicit proof requirements, not a device/storage driver.
- [Report footer](report_footer.c) and [header](report_footer.h), ordinary ASCII formatting and CRC presentation.
- [Adaptive pump interval](adaptive_pump.h), bounded software delay calculation, no controller I/O.
- Three byte-identical [font/layout files](../../components/visual-layout-checkpoint-1700/README.md) are stored once in the existing recovered visual component.

[Source-file manifest](source-files.csv) records actual original relative member path, size, SHA-256, canonical repository path and attribution. Original source other than font data has no explicit project-wide licensing grant in the preserved source; no new license is asserted. See [LICENSES](../../LICENSES.md) and [UPSTREAM](../../UPSTREAM.md).

The full mixed archive remains private. Hardware control and firmware-specific security machinery, raw binaries, keys, private logs, and unreviewed upstream/proprietary files are not included. No new firmware compilation or hardware test was conducted during this review.

DIAG33 archive contains numbered build logs 50/51; DIAG34 archive contains numbered build logs 52/53. Their changed payloads mainly concern UFS/USB hardware integration and are not represented as full redistributable snapshots. No original DIAG31-to-35 reproducible build chain is claimed here.

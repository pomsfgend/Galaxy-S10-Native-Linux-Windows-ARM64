# Критерии готовности / Release checklist

[Canonical progress ledger](../../PROJECT-PROGRESS.md)

No release claim is made until hardware evidence exists. Research checkpoints are not end-user releases.

## Version checklist
- [ ] Exact version, upstream pins, target model/revision and source manifest.
- [ ] Clean reproducible build, correct architecture, module/DTB/initramfs and relevant package provenance.
- [ ] Offline tests and artifact hashes; verification outcomes and any failing case.
- [ ] Hardware test on exact model, recorded deployment status and actual boot results.
- [ ] Linux: working desktop, display, input, audio, Wi-Fi/BT, orientation, charging, measured performance and stability; record component statuses independently.
- [ ] Windows: conventional firmware/ACPI/UFS handoff, native kernel and desktop, core hardware checks. Boot of each OS through common selection and return path both verified.
- [ ] Known-good recovery route, logs and rollback documented and verified where possible.
- [ ] Clear operator guide for the exact release, licensing and redacted public evidence.

## How to update this Wiki
Append the new version to the canonical milestone ledger; link exact source/receipt. Record offline PASS/FAIL and hardware PASS/FAIL/PENDING separately. Recompute the color bars only from the fixed milestone rows, document denominator changes, and mirror the summary in both README branches and Home. Preserve version history and cite failures explicitly. Update the Wiki pages affected by the version; links should point to immutable evidence where available, with the ledger as the current authoritative status.

[Version history](Version-History.md) · [Release listing](https://github.com/pomsfgend/samsung-s10/releases) · [Contributions](Licensing-and-Contributions.md)

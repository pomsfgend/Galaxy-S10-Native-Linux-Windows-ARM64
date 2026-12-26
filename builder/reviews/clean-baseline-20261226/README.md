# Isolated clean historical baseline reproducibility review

## Clean historical baseline builder audit — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the current v9/#120 kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/samsung-s10/tree/linux/builder/reviews/clean-baseline-20261226).

The exact nine sanitized files are recorded, eight source/proof/test files and the original public manifest. No binary or private log. Metadata controls are review-only optional source patches, not an installed builder modification.

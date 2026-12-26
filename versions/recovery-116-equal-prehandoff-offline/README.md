# UEFI №116 equal-layout prehandoff offline/source checkpoint

SM-G973F beyond1lte, Exynos9820. Full isolated EDK2 compile RC0, 63 PE images, FVMAIN_COMPACT 2,097,152 B (56% used), total 17m59s. Standard Android BOOT v1 packaging verification passed: 2,465,792 bytes, SHA256 `46c21586e0d9e1d10c934b3b2beb1550f951f5a718b0944cc49f8c330c03487a`. This is structural consistency, not a signed/accepted/runtime firmware test.

The offline equal layout is Linux #39 and planned Windows #41 (LBA 18,193,408–30,400,511 inclusive, 50,000,297,984 bytes at 4Kn); ESP #37 and Recovery retained, all 39 unaffected entries preserved in an offline dry-run. No on-device GPT write or Windows install. The compiled engineering profile uses a private planned GUID, not an actual device GUID, and deliberately refuses to proceed before actual BCD verification. The source copy in this publicable checkpoint includes a **disabled, unbound** profile example only: no unique partition identities, private planned header, generated binary, BCD or raw GPT.

## Windows UFS status

Author reference: [wu4nk/exynos-woa 55d548042a3078640c380923e1a9d7067f753f4e](https://github.com/wu4nk/exynos-woa/tree/55d548042a3078640c380923e1a9d7067f753f4e). The author's G973F v0.2.2 reports hardware results with a custom UFS implementation; v0.2.3 was only built. The existing #115 lifecycle differs; ordinary public ACPI descriptions and EFI DiskInfo alone do not provide compatible UFS controller ownership. A driver package adapted to the local geometry was linked (ARM64 WDK), catalogs generated with 10_NI_ARM64 signability RC0 and engineering test signatures generated on a separate local package. These do not prove authorization by a Windows installation or a real hardware owner. No driver installation, trust-policy changes, certificate or private key publication.

The [review-only UFS ownership model](ufs-handoff-review/README.md) passed 18 synthetic observations; no physical IO, no deployable UFS transport, no hardware proof. The actual owner/provider and common per-OS boot route remain blockers. Existing working Linux U-Boot is preserved.

The official upstream packaging receipt lists only hashes and public source provenance. The packaging verification example is normalized to accept a local directory argument; no local absolute path is published. The disabled source example is not a flash instruction.

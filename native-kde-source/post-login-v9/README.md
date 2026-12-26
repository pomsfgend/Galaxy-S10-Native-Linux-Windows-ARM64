# Checkpoint v9 — source only, 26.12.2026

Exact target SM-G973F beyond1lte, Exynos9820 rev26. Build returned RC0. The independent verification checked 24/24 ARM64 modules (BTF/vermagic), 1400/1400 referenced symbol CRCs and 37/37 archive members. Local source and outputs are isolated from the working fallback; no phone installation or hardware test claimed.

## Outcomes
| Item | Offline verification |
|---|---|
| Kernel Image | 39,363,072 bytes; SHA256 `bcbb001886d1f6aeda2af6010acc1c1bf987f04f426f5a9c68ba36dbcf695d51` |
| Exact release | `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9` |
| Module archive | 7,880,258 bytes; SHA256 `17010b19859a7c025e28b9dbe9d564166d269db5097314c9703fe8df9b7ad1db` |
| Module.symvers | SHA256 `c0ec474a3b5a498884baf20304ecabe48c53910275dc1027c1503718d80d8a56`, byte-exact to baseline |
| BCM4375 brcmfmac | SHA256 `a5f6e10c14f385e85423a0ee38cbed72a2e63562bc2556173936ccbb69d19b1c`; 272/272 imported CRC |
| Native BCM4773 sensor | SHA256 `7b4c3d9851f7a1a8ead02cc54eb60abd727d5b8ba83329183316cdc0a33248dc`; 54/54 imported CRC |
| Guarded DECON | SHA256 `dd03d82ce42b2f74391c7817bba0f3857746064bd2424eef85dda5b9223c716a`; 110/110 CRC |
| Combined candidate DTB | SHA256 `a933fc9563c5cea266f2dbbe7de80e9033990489a74361fb796e77ff49811caa`; structural comparison PASS |
| Audio selector | source compile + 13/13 synthetic tests, default OFF; no hardware gains/firmware activated |
| Audio virtual route planner | 12/12 synthetic tests; review-only, prints proposed limit, executes nothing |

## Provenance and constraints
- Original kernel cf43bd497a4775d2adc996d1a97f0af552e5874c, [omnipha](https://github.com/omnipha/linux-samsung-s10-exynos9820).
- Wi-Fi candidate uses [tannerbruhn commit 20764dc5013202fd8f5cea79577776f3456644c0](https://github.com/tannerbruhn/exynos-9820-mainline-linux/commit/20764dc5013202fd8f5cea79577776f3456644c0) as reference for the narrow BCM4375 rev5 firmware initialization fix; [author report #550](https://github.com/omnipha/linux-samsung-s10-exynos9820/issues/550) confirms an independent device, not this handset's CID. No OEM NVRAM files included.
- Native sensor reference: [Fedora port e39360d44762d922d625950f74c01f0dbb44c323](https://github.com/AurexDev/fedora-beyond1lte/tree/e39360d44762d922d625950f74c01f0dbb44c323), exact 0004 source patch Git blob d0b16d09c8b62f1feae25f567a30d6523e0ab689. Exact OEM device-local firmware is excluded; axis orientation still unverified.
- Clock/DT source diffs are adapted to the pinned cf43 tree; the Fedora patch itself is a reference, do not apply its clock changes twice. A few diff headers and verification script paths are normalized to remove local paths as documented in the manifest. No binary or private firmware is published.
- Old kernel/module/initramfs fallback remains separate. No phone activity during these build checks. The matching v9 initramfs, final BLS, and actual hardware run remain separate gates. KWin package not yet confirmed.

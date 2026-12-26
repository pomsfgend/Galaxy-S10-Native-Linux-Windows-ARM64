
## 26.12.2026 — staged v9 and KWin candidate

**Final kit update (26.12.2026):** Windows #41 image and #120 BOOT physical readback passed, 50/50 geometry preserved; both new OS startups pending, TWRP/no reboot. [Sanitized final kit](final-physical-kit-receipt.json). The inactive staging receipt below is historical.

- Linux v9 integrated Image, initramfs, matching 24 modules / 1400 CRC checked. Physical staged inactive profiles; protected ESP 214 files unchanged during this stage. Wi-Fi A/B separate firmware paths 6/6 verified, both inactive. No successful radio or new kernel boot claim.
- Native KWin 6.8.4 candidate compile and artifact complete; signed AArch64 clone package installation, 2309 files intact, loader relocation/runtime version and official rollback pass. Physical package stage: 63 dependencies exact, signed installation, package integrity/loader/version check PASS, defaults off; no compositor gesture test or reboot.
- Equal GPT transaction separately verified: Linux 49,999,249,408 B, Windows 50,000,297,984 B; 39 other entries preserved byte-exact and both header/entry CRCs PASS. Linux filesystem UUID preserved (not public). Windows image write not complete at this checkpoint and neither OS has booted in the new layout.

[Public staged evidence](native-kde-source/post-login-v9-stage/) · [Canonical project matrix](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md)

# Standard GOP animation adapter — isolated ARM64 component

Independent source for the agreed experimental animated loading screen. Uses existing public UEFI Graphics Output Protocol (GOP) and the [portable playback core](../README.md); no register access, mode change, boot-policy modification, timers or log filtering. Ordinary errors/menu state stop playback so the caller can render its usual messages.

## Files and evidence
- `G973fSplashGop.c/.h` — adapter source.
- `test_gop_adapter.c` — isolated host fixture using genuine EDK II public types. Requires the local previously prepared `splash180.bin` asset; the artwork/packed binary is not distributed in this source-only repository.
- [INTEGRATION.md](INTEGRATION.md) — ordinary caller lifecycle requirements, not a firmware installer.
- [BUILD-PROOF.txt](BUILD-PROOF.txt) — actual clang-19 ARM64 COFF and host fixture results. The output object SHA256 was `09a6e96660e59fbe67f385515726841d0ed01ec5c4c13c4364249a3cd9826946`.

Build used genuine [EDK II stable202411 public headers](https://github.com/tianocore/edk2/tree/edk2-stable202411) and the previously checked splash player, with public [UEFI GOP specification](https://uefi.org/specs/UEFI/2.10/12_Protocols_Console_Support.html). Original source and pre-build manifest are preserved locally. No third-party headers or binary objects are included here; obtain them through their upstream license.

This component **has not been integrated into or tested in UEFI №111**. Exact #111 source/lifecycle unavailable. Neither a BOOT artifact nor a flash procedure is supplied. See [source index](../../../SOURCE-INDEX.md).

# Generic manual Windows Boot option candidate (source only)
Original exact-device variant remains private and unchanged. This generic variant accepts expected GPT partition identities/extents as caller-supplied normal configuration, and uses synthetic fixture identifiers only. Caller must be genuine BDS explicit selection with a real native owner callback; no provider is supplied. Standard Boot####, canonical Microsoft BootMgr file, verified ordinary GPT logical BlockIO/DevicePath, SecureBoot state unchanged, no direct image loader, no custom trust or raw hardware control. Standard EDK2 BootManager retains its normal policy and may use ordinary fallback; no own variable writes. This is not a full BOOT or a working native storage owner. No current device integration. Public API provenance: https://github.com/tianocore/edk2/blob/edk2-stable202411/MdeModulePkg/Include/Library/UefiBootManagerLib.h and UEFI specification. Host mock is never a runtime provider.

## Новый вариант v2

[Standard-native-v2](standard-native-v2/README.md) removes the proposed custom `OwnerReady` callback and instead validates ordinary UEFI protocols and full GPT device paths. Actual ARM64 COFF compile and synthetic host tests passed; the previous version remains preserved above. It is not integrated into a full BOOT. The separate [inert INF patch](inert-recovery112/manual-boot-inert-inf.patch) was dry-run checked against the exact older source with v1; it adds one source entry only, no launch callsite and no hardware action.

## Новый вариант v3

[Standard-boot-option-v3](standard-boot-option-v3/README.md) adds explicit ordinary creation/reuse of a canonical Windows Boot#### option without automatic launch; prior v2 source preserved. Real ARM64 compilation and mock EDK2 API tests passed. No device NVRAM or firmware was changed, and genuine native provider/BDS menu integration is still needed.

## Новый вариант v4

[Explicit menu integration v4](explicit-menu-integration-v4/README.md): actual old-tree source patch adding a separate explicit Windows action and standard native-volume resolver with confirmation. Generic and independently prepared private local profile ARM64 compile/test PASS; public files contain no actual partition IDs. Whole firmware link and physical boot remain unverified. Earlier v1–v3 are preserved.

# Recovery #114 — controlled upstream-core offline comparison

This is a new isolated recovered-source candidate, not the original #111. The purpose is to compare normal upstream DXE core behavior after the #112 startup exception and the #113 historical dependency-link failure. The firmware and structural package were built offline. No device was flashed or operating system started, and no hardware correction is confirmed.

## Exact source provenance

- Current [Mu-Silicium main](https://github.com/Project-Silicium/Mu-Silicium/tree/afbb34fc538b63ded6b767e644f800c55313e854) pins [Mu Basecore e6a6ed8](https://github.com/microsoft/mu_basecore/tree/e6a6ed8c952a8562f220365c5a45259b2b105657). Against this correct pin, the recovered Basecore matched 8405/8421 tracked files, zero missing. Nine modified files were reproduced byte-for-byte by the four official Mu-Silicium project patches; the remaining seven were a custom optional core tracing integration.
- The seven core files are restored as the complete exact official source unit for this comparison. The previous tracing source remains preserved privately; its optional post-handoff tracing is not active in this build. Normal verification policy and the official project patch set are retained. The official v1.2.0 static crypto source and runtime library configuration are retained, not replaced by placeholders or older incompatible APIs.
- The newer adapter was verified against [Microsoft OneCrypto v1.2.0](https://github.com/microsoft/mu_crypto_release/releases/tag/v1.2.0-OneCrypto): all 579 tracked adapter blobs matched. Historical comparison #113 failed module linkage and is documented [here](../recovery-113-offline/).
- Ordinary nine-frame visual presentation, compact fatal error report, and dedicated standard filesystem BDS reporting remain in the source; real persistence requires a functioning filesystem provider. These are not hardware-verified features.
- Final source manifest: 49,391 entries, all reread and verified, SHA-256 `03902b7336ce183c5a87cc90329e25e59a261fb2177d5afbcfe7ec3563642871`.
- Private source delta ZIP: 2,941,036 bytes, CRC verified, SHA-256 `3d330d86168ab10d033a9c6ce53e6a5a1d1ba10ad1bf1085a05ef3af5ba4f171`. It remains private because it contains local profile data and mixed-provenance source. No exact #111 equivalence is claimed.

## Offline build result

- Completed 2026-12-25 22:16:05 local time, elapsed 9m44s, exit 0. Standard post-build verification: **63 images verified**, not 63 hardware tests.
- Log SHA-256 `158c37caac345592fdd3b96f2932723b6508ae9feb5abaaba23355ff4a6ede58`.
- Crypto library: 754/754 expected object files built. DxeCore, SecurityStubDxe, VariableRuntimeDxe, UfsDxe and BdsDxe linked successfully.

| Artifact | Bytes | SHA-256 |
|---|---:|---|
| SILICIUM_UEFI.fd | 2097152 | 5e1d79a9c6d6e1cb131729f100345ea9dd7a39abd4e1d604cdddc1a0ed5e367b |
| FVMAIN_COMPACT.Fv | 2097152 | 5e1d79a9c6d6e1cb131729f100345ea9dd7a39abd4e1d604cdddc1a0ed5e367b |
| FVMAIN.Fv | 6230016 | 7dcf75f0b6b959b98cede9520e7e71243295e72c13d1a36620026ba41fe85575 |
| Android BOOT v1 structural candidate | 2465792 | 42d69437e33f61105cdba7d056c05cd964fa317801bdcd9c2905f9a70b2ea2ca |

The structural Android package uses the original pinned [Mu-Silicium packaging source](https://github.com/Project-Silicium/Mu-Silicium/tree/a8ca6f0d63709a55f66e8f68b0356da4a7cc75d5); all seven input Git blobs, payload, model DTB, ramdisk and alignment verified. Structural checks are not a signature-chain or bootloader admission proof. The artifact is retained privately as an offline test candidate, not published as a binary or release.

The development phone has defective CC1/CC2 lines and modem. These constraints do not establish hardware limitations for all SM-G973F units. Actual startup and driver operation remain open.

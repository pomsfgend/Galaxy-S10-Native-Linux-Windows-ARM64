# Recovery #113 — offline comparison result

A separate source candidate was prepared from the preserved #112 source, not a reconstruction of the original #111. This is a historical dependency compatibility comparison, not a distribution or deployable image.

## Source and build evidence

- Exact source snapshot: 49,391 entries, all reread and verified; SHA-256 manifest `45e87f66a1d29226c9e0a5aa83cf41cd301fdcde756b178b4ca57faf01901788`.
- Private source delta ZIP: 2,707,566 bytes; CRC verification passed; SHA-256 `32b201b098d30e2f2a9d8c49918b95ebf15b240bf6793b3488885d30b87e677f`. It is not published because it contains local device profile and other private material. The #112 base and menu snapshots remain unchanged.
- Reviewed source changes: nine-frame visual presentation, compact fatal error report, unique diagnostic marker, ordinary standards-based filesystem report export, and exact original historical Mu-Silicium dependency selection. No verification or trust-policy change was made.
- Full offline compile terminated 2026-12-25 at 21:49:03, exit 1. Log SHA-256 `9edf5e438ecd14a82e88f3fe6b9a2418210f295f02dac9badd759f48414d01c0`.
- Historical crypto library compiled 693/693 expected object files and archived an actual 17,403,360-byte library, SHA-256 `ba7f9d0348cc54f7362557c6ce7e937013e2fa5324743b5118d6eba6b7b0e722`.
- Final module linkage failed because the newer recovered Basecore requires newer cryptographic service APIs that the older exact Mu-Silicium adapter does not provide. No complete FD/Android BOOT was produced. No device action.

## Source provenance and next step

- The historical standard [Mu-Silicium source pin](https://github.com/Project-Silicium/Mu-Silicium/tree/a8ca6f0d63709a55f66e8f68b0356da4a7cc75d5) contains a coherent original OpenSSL 3.5.5 package; 333/333 adapter files and 5787/5787 OpenSSL tracked blobs matched the saved source. It is not a security-current distribution candidate.
- The newer original #112 dependency is the official [Microsoft OneCrypto v1.2.0 release](https://github.com/microsoft/mu_crypto_release/releases/tag/v1.2.0-OneCrypto). Static adapter source provenance was verified against its exact tag. The official [Mu Basecore release](https://github.com/microsoft/mu_basecore/tree/v2026080000.0.9) provides the matching newer API family and a versioned external provider, but platform-specific runtime/dispatch integration must be established before switching provider architecture.
- Next requirement: coherent supported source/library configuration that preserves normal verification and runtime behavior; no placeholder or bypass of missing APIs.

The development phone has defective CC1/CC2 lines and modem. These constraints do not establish hardware limits for every SM-G973F device.

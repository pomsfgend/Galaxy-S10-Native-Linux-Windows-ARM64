# Mu №123: воспроизводимость исходников / Source reproducibility

**RU:** Это документированный исходный checkpoint, не готовый публичный сборщик. Полный Mu №123 был реально собран локально (RC0, 26m35s, 63 ARM64 PE); FD 2 MiB SHA-256 `ce97f39cf4aa0c9f6e0919b810d9abef99375221b84f0c9e91f7c66222b06d26`, BOOT v1 2465792 Б SHA-256 `dbe66130f9195c2d8acc8211189029b3be752ecee08b756a4922f390decd7eb1`. Это структурный офлайн-результат, не успешный аппаратный запуск. Полный изменённый исходник №123 не опубликован; предыдущие частные профили, восстановленные таблицы и ограниченные ресурсы требуют законно полученных входов и проверки происхождения. Не скачивайте неизвестные бинарники, не изменяйте проверку подписей.

**EN:** This is a source reproducibility checkpoint, not a fully reproducible public build. Full local Mu #123 completed with RC0 in 26m35s (63 ARM64 PE); FD and BOOT hashes above. Offline structural evidence only; no hardware boot or trust admission. Exact modified #123 source is not fully public: preceding private overlays, reconstructed tables and restricted resources require lawful provenance and input validation. No unknown binaries or trust-policy changes.

## Public source reference / Публичные исходные ссылки

The actual historical DIAG31 ancestry was verified against the upstream GitHub tree (6/6 gitlinks match local archival record): [Mu-Silicium 96d84def](https://github.com/Project-Silicium/Mu-Silicium/tree/96d84defd36bc14748b9d5655cdb9aa9ac7e8035). It is **not the exact #123 overlay**. The separately pinned [packaging reference a8ca6f0](https://github.com/Project-Silicium/Mu-Silicium/tree/a8ca6f0d63709a55f66e8f68b0356da4a7cc75d5) has different gitlinks; do not silently substitute. See `source-inputs.json`.

A clean checkout for **source inspection only**:
```sh
git clone --no-recurse-submodules https://github.com/Project-Silicium/Mu-Silicium.git mu-reference
cd mu-reference
git checkout --detach 96d84defd36bc14748b9d5655cdb9aa9ac7e8035
git submodule status
```
Review upstream licensing before obtaining submodules; the Device-Binaries input must be obtained by the builder only from an authorized source under its applicable terms; it is not redistributed here. Other open upstream references are pinned in the JSON. Do not fetch the moving default branch in place of these pins.

## Exact-source local checkpoint / Проверка локального исходника

`verify_inputs.py` is read-only. Point it at a lawful copy of frozen #123 (`frozen`), or at the coherent overlay after ordered application (`coherent`). Missing/mismatched files fail; matching the listed subset is **not** full-tree closure or permission to flash.
```sh
python3 verify_inputs.py /path/to/authorized-local-tree frozen
python3 verify_inputs.py /path/to/authorized-review-copy coherent
```

Local verified toolchain: Ubuntu WSL, LLVM/CLANGPDB 19.1.1, Python 3.12.3, Git 2.43.0; Python packages edk2-pytool-library 0.23.18, edk2-pytool-extensions 0.31.7, antlr4-python3-runtime 4.13.2, regex 2026.12.10, pefile 2024.8.26, coloredlogs 15.0.1. These are observed top-level versions, **not** a transitive package lock. Official upstream Building.md/setup_env.sh describe Linux dependencies. Exact historical standard build entry:
```sh
python3 Platforms/Samsung/beyond1ltePkg/DeviceBuild.py TARGET=DEBUG ENABLE_SECUREBOOT=1 FD_BASE=0xc9000000 FD_SIZE=0x200000 FD_BLOCKS=0x200 DEVICE_MODEL=0
```
Do not execute that command expecting the same result from the public reference alone. Build only an authorized complete separate local source tree after input verification. Packaging uses the exact pinned a8ca6f0 reference resources; hashes are receipts only, not copies of firmware or DTB/ramdisk.

## Coherent timer / Согласованный таймер

Apply 01 and 02 from [component review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-mu123-timer-component-review), then 03 (included here) to a separate matching frozen tree, checking before/after source hashes and each patch before application. Source overlay applies cleanly; complete build status separate. Virtual timer and local zero-frequency fallback are component-local; standard EFI event witness is diagnostic-only, iteration cap not an independent time guarantee. No Windows kernel, native storage ownership or actual timer delivery claimed. Optional untested 04 excluded.

## Remaining closure / Недостающие компоненты

- Exact licensed public delta from DIAG31 through #122/#123, including provenance of private ACPI/profile source and tables; do not expose device-bound identifiers.
- Complete dependency/transitive version and generated input closure, exact lawful packaging resources and source/toolchain hash manifest.
- Independent build of complete public licensed source, compare actual PE/FV/BOOT and explain timestamp/metadata differences; do not claim bit-identical result now.
- Actual on-device timer/IRQ/ACPI, native UFS, and Windows kernel admission remain separate. No phone operation is part of this source checkpoint.

**Actual local verifier / Фактическая локальная проверка:** frozen 5/5 + coherent 3/3 PASS. See verification.json. Only these subset inputs were checked.

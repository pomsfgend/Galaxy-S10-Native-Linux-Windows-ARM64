# Windows ARM64

> **Текущая проверка / Current review:** UFS r8: 254/254 host checks, 12 ARM64 COFF library members; native SYS, real controller owner and Windows boot not verified. / UFS r8: 254/254 хостовых проверок, 12 ARM64 COFF-объектов; SYS, владелец контроллера и запуск Windows не подтверждены.

Windows 11 Pro ARM64 23H2 image was written to the reference phone, but Windows kernel/desktop has not booted. The sources below are isolated components, not installable SYS/INF/CAT.

## Разработка / Development

Windows x64/ARM64 host: Visual Studio with Desktop C++ workload, matching Windows SDK and ARM64 WDK. Use the supported combination from [Microsoft WDK installation](https://learn.microsoft.com/en-us/windows-hardware/drivers/download-the-wdk); historical reference 10.0.26100.4204. The [bootstrap](../build/README.md) uses Linux Clang 19 host-only WDK fixtures (not real Windows kernel or hardware). No script silently changes signature or boot settings.

- [UFS PnP lifecycle](../drivers/ufs-pnp-lifecycle-isolated/)
- [UFS workspace/DMA contracts, HCI and durability](../experiments/20261227-handoff-review/windows/)
- [Native UFS r4–r7 (229 cumulative host checks)](../experiments/20261227-native-ufs-r4-r7/)
- [Native UFS r8: standard INQUIRY, 254 cumulative host checks](../experiments/20261227-native-ufs-r8/)
- [ACPI / bootloader](../bootloader/README.md)
- [Touch parser, battery decoder and visual components](../components/)
- [Windows and dual-boot status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki/Windows-and-Dual-Boot)

Доработка драйвера выполняется в исходной папке, тестом на обычном ПК; не заявляйте аппаратную готовность по одному компилятору. / Develop in the canonical source folder; host compilation is not hardware readiness. Real platform owner, native SYS integration and standard admission remain separate. Use official WDK API validation and package/signature verification where applicable.

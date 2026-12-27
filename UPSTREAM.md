# Авторы и исходные проекты

Этот проект не присваивает авторство внешних работ. Здесь сохранены ссылки и использованные ревизии для проверки совместимости; наличие ссылки не означает перенос работающего драйвера на SM-G973F.

| Источник | Авторы / участники | Ревизия и лицензия по источнику |
|---|---|---|
| [EDK II](https://github.com/tianocore/edk2) | TianoCore contributors | BSD-2-Clause-Patent; конкретная ревизия активной №111 не установлена |
| [Mu-Silicium](https://github.com/Project-Silicium/Mu-Silicium) | Project Silicium contributors, включая Robotix22, N1kroks, halal-beef, Arminas Keršys (согласно upstream NOTICE) | Лицензия репозитория BSD-2-Clause; отдельные файлы имеют собственные условия. Код этого проекта в данную публикацию не включён |
| [Renegade Project edk2-msm](https://github.com/edk2-porting/edk2-msm) / [edk2-exynos](https://github.com/sonic011gamer/edk2-exynos) | Xilin Wu, Molly Sophia, Marijan Limov, J0SH1X и contributors (согласно upstream NOTICE) | Источник архитектурных сравнений; условия проверять по конкретному файлу |
| [ilyatbn/exynos-woa](https://github.com/ilyatbn/exynos-woa/tree/b5696c14cd75d4e748c9d0b64516613f9f124766) | ilyatbn и exynos-woa contributors | `b5696c14cd75d4e748c9d0b64516613f9f124766`; BSD-2-Clause-Patent в корне, отдельные драйверы имеют дополнительные BSD/MS-PL notices |
| [wu4nk/exynos-woa, beyond1lte-port](https://github.com/wu4nk/exynos-woa/tree/55d548042a3078640c380923e1a9d7067f753f4e) | wu4nk и upstream exynos-woa contributors | `55d548042a3078640c380923e1a9d7067f753f4e`; корневая лицензия BSD-2-Clause-Patent, отдельные файлы лицензируются отдельно |
| [ztOS-beyond1lte](https://github.com/x13alx/ztOS-beyond1lte/tree/f7c94c863513b10ae1e17716c87fafe03ca2fcd8) | x13alx и contributors | `f7c94c863513b10ae1e17716c87fafe03ca2fcd8`, GPL-3.0; отдельные файлы имеют собственные лицензии |
| [SM-G973F-Kernel](https://github.com/grant-h/SM-G973F-Kernel/tree/a6c2623ef5ce4644e701d689e60809b0553cf01d) | Samsung kernel authors, Linux contributors; публичная копия grant-h | `a6c2623ef5ce4644e701d689e60809b0553cf01d`; GPL-2.0 kernel и индивидуальные условия исходников |
| [LineageOS android_kernel_samsung_exynos9820](https://github.com/LineageOS/android_kernel_samsung_exynos9820/tree/a412cfaf86b980ce35cae96a35f678c8ea551575) | Samsung, Linux и LineageOS contributors | `a412cfaf86b980ce35cae96a35f678c8ea551575`; GPL-2.0 kernel и индивидуальные условия |
| [Windows driver samples](https://github.com/microsoft/Windows-driver-samples) | Microsoft и contributors | Примеры и документация WDF/SPB/VHF; отдельные лицензии проверяются перед переносом кода |
| [omnipha/linux-samsung-s10-exynos9820](https://github.com/omnipha/linux-samsung-s10-exynos9820/releases/tag/beyond1lte-kernel-cf43bd497a47) | omnipha и contributors Linux/Samsung | Проверенный архив exact beyond1lte, `cf43bd497a4775d2adc996d1a97f0af552e5874c`; исходный код ядра под GPL-2.0 и индивидуальными условиями; архив не включён. |
| [chiffathefox/u-boot](https://github.com/chiffathefox/u-boot/tree/exynos9820) | chiffathefox и U-Boot contributors | `c07be9b63f378aeed1e4c2bdf24e5243d5e24b70`; GPL-2.0 и индивидуальные условия; только исследованная ссылка, не аппаратный результат. |
| [Arch Linux ARM](https://archlinuxarm.org/) / [KDE](https://kde.org/) / [QEMU](https://www.qemu.org/) | соответствующие проекты и contributors | Дистрибутив и зависимости с собственными лицензиями; внешние пакеты не включены |

Официальный Windows/WDK: [Windows ARM64 ISO](https://www.microsoft.com/software-download/windows11arm64), [WDK](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk). Издания Windows и SDK/WDK не являются исходным кодом этого проекта и не распространяются здесь.

Полные upstream LICENSE/NOTICE/CREDITS находятся по указанным ссылкам в точных ревизиях. Если в будущем добавляется сторонний исходник, необходимо сохранить его лицензию, авторство и требуемые notices.

---

## English — Authors and upstream projects

This project does not claim authorship of external work. Links and used revisions are retained for compatibility review; a link does not establish a working driver port to SM-G973F.

The shared table above identifies upstream links, authors, exact revisions and licenses. English notes in the same order:

| Upstream | Revision and license notes |
|---|---|
| EDK II | BSD-2-Clause-Patent; active #111 revision not established |
| Mu-Silicium | Repository BSD-2-Clause; individual files have their own terms. Code not included here |
| Renegade Project edk2-msm / edk2-exynos | Architectural comparison reference; check terms per file |
| ilyatbn/exynos-woa | BSD-2-Clause-Patent at root; individual drivers have additional BSD/MS-PL notices |
| wu4nk/exynos-woa, beyond1lte-port | Root BSD-2-Clause-Patent; individual files licensed separately |
| ztOS-beyond1lte | GPL-3.0; individual files have their own licenses |
| SM-G973F-Kernel | GPL-2.0 kernel and individual source terms |
| LineageOS android_kernel_samsung_exynos9820 | GPL-2.0 kernel and individual source terms |
| Windows driver samples | WDF/SPB/VHF examples and documentation; individual licenses must be checked before porting code |
| omnipha/linux-samsung-s10-exynos9820 | Verified exact beyond1lte archive; GPL-2.0 kernel source with individual terms; archive not included |
| chiffathefox/u-boot | GPL-2.0 and individual terms; researched reference only, not a hardware result |
| Arch Linux ARM / KDE / QEMU | Distribution and dependencies under their own licenses; external packages not included |

Official Windows/WDK: [Windows ARM64 ISO](https://www.microsoft.com/software-download/windows11arm64), [WDK](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk). Windows editions and SDK/WDK are not this project's source code and are not distributed here.

Full upstream LICENSE/NOTICE/CREDITS are available at the shared links for the precise revisions. If third-party source is added in the future, preserve its license, attribution and required notices.

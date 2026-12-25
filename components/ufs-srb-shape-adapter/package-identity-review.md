# Exynos9820 StorPort package identity review (noninstallable)

This is a source-only readiness checklist, NOT an INF, CAT, generated package or install authorization. No SYS is copied into this directory. The currently linked native PE is solely offline compile/link proof: 58,880 bytes, ARM64, SHA256 05EAB7042F3DEFED31F24065BF3D82B6532B24E0E124553B8B492D0ACB249044, Authenticode NotSigned. Built from public source pinned wu4nk/exynos-woa 55d548042a3078640c380923e1a9d7067f753f4e. Actual compiler profile source defaults enable RW with author-specific fences while unchanged original INF says Read-Only. This mismatch and target GPT/resource evidence mean it is not an honest deployable package. A proposed new INF without matching tested semantics is premature.

| Candidate metadata | Verified origin / required condition |
|---|---|
| Hardware ID ACPI\EXYN9820 | Published reference INF exact ACPI ID; current live Windows enumeration and matching platform contract still required. |
| Class SCSIAdapter / {4D36E97B-E325-11CE-BFC1-08002BE10318} | Published source INF; not yet admission to target. |
| NTARM64.10.0...19041 | Published target decoration, not proof of actual 22631 runtime compatibility. |
| Boot-start SCSI Miniport | Published service class, valid only after real target boot-critical storage semantics and supported hardware lifecycle are demonstrated. |
| SYS/INF/CAT | Existing linked SYS is unsigned and wrong layout policy. No package generated. Must use final compatible build, accurate provider/product description/licensing and complete package, not repurpose the misleading old INF. |
| Standard WDK verification | InfVerif and Inf2Cat for intended ARM64 Windows release after correct compatible source profile/INF established; no fake catalog, no manual driver-store copying. |
| Signing | Valid Microsoft Hardware Dev Center/WHCP-HLK production route and verify complete package/signature before ordinary supported installation. |

Next empirical prerequisite: independent ordinary read-only Windows boot/diagnostics from existing signed 23H2 media and exact platform live PnP/resource evidence. Then prove normal storage semantics and device identity/geometry using a genuinely compatible signed package and an authorized controlled test. Current isolated request-shape checker/adapter is not linked into this or any SYS; it cannot start or alter hardware. Driver suitability requires owner, normal PnP/resource contract, truthful storage geometry, real read/write durability and lifecycle, valid signing and hardware evidence. No trust/CI changes.

Primary references:
- https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/Exynos9820Ufs/Exynos9820Ufs.inf
- https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/Exynos9820Ufs/build-ufs.ps1
- https://learn.microsoft.com/en-us/windows-hardware/drivers/install/device-installation-files
- https://learn.microsoft.com/en-us/windows-hardware/drivers/develop/validating-windows-drivers
- https://learn.microsoft.com/en-us/windows-hardware/drivers/devtest/inf2cat
- https://learn.microsoft.com/windows-hardware/drivers/dashboard/driver-signing-offerings

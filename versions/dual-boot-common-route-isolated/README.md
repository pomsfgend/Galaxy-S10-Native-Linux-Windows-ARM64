# U-Boot common description routing, isolated source candidate

The working Linux boot stays unchanged. `ROUTE_DEFAULT` does not mutate any table and returns responsibility to the original Linux route. An explicit selected OS may switch between an already-prepared firmware-owned FDT and ACPI RSDP using standard UEFI InstallConfigurationTable. The helper does not prepare tables, free/allocate memory, start an image, alter image authentication or touch storage. It refuses missing providers, unknown existing tables, and simultaneous ACPI/FDT. Any mutation failure prevents launch; the old descriptor is restored if possible, otherwise the caller must stop.

## Exact source evidence

The preserved U-Boot dec4927 quiet source has EFI BootManager and DT fixup/initrd but ACPI, CPU driver, GICv2 driver and bloblist disabled. `lib/efi_loader/efi_helper.c:efi_install_fdt` implements EBBR FDT/ACPI exclusion at build time; when GENERATE_ACPI_TABLE is enabled it only carves DT reservations, not FDT publication. `lib/efi_loader/efi_bootmgr.c:efi_bootmgr_run` skips option/distro DT loading under that build flag. `lib/efi_loader/efi_setup.c:efi_init_obj_list` currently registers ACPI globally if built with ACPI. `lib/acpi/acpi_table.c:alloc_write_acpi_tables` emits ACPI at EVT_LAST_STAGE_INIT. A real common implementation therefore requires ordinary lazy per-choice publication without breaking the existing DT/memory reservation path, not enabling global ACPI and hoping Linux still runs.

`drivers/cpu/armv8_cpu.c` emits a GICC using dev_seq and generic enabled flags; this does not prove actual GICv2 target/interface or secondary CPU startup. `arch/arm/lib/gic-v2.c` ACPI operation emits GICD only. The exact Exynos board lacks a board FADT, GTDT and PPTT writer. No board-specific ACPI producer is present in this candidate. Mu's GIC ownership evidence does not establish that U-Boot owns the same runtime interface. Do not copy unproven CPU tables or enable parking/PSCI by assumption.

## Verified

- `test_description_route.c`: host C11 GCC -Wall -Wextra -Werror, 12 scenarios PASS, including unchanged default Linux, missing ACPI, exclusive transitions, foreign-table refusal, rollback success/failure.
- `efi_description_route.c`: compiled against actual preserved quiet U-Boot generated config and exact EFI helper cross-compiler flags with redirected source/output, RC0; AArch64 ELF relocatable object. No source was changed in the preserved tree.
- Not linked into firmware, not deployed, no Windows or Linux runtime result claimed.

## Integration prerequisites

1. Keep the existing normal Linux path working and ensure each FDT is copied/fixed/validated with all normal memory reservations and any applicable measured-boot policy.
2. Implement a genuine board ACPI provider using the actual U-Boot platform identity and owner, publish one coherent BSP-only set until secondary startup and GIC targets proven, reserve/reclaim memory using ordinary EFI mapping. No arbitrary physical register accesses or trust changes.
3. Defer platform description choice until explicit user-selected normal OS entry; make both publishers prepare their data before switching the owned configuration-table entry. Apply the route helper, verify EBBR exclusive description and correct memory mapping, and only then continue through normal firmware image verification/BootMgr and StartImage if approved. If any step fails, do not launch. No automatic Windows entry.
4. Test Linux first (baseline intact), then Windows normal startup only after ACPI and storage ownership/appropriate production driver prerequisites are validated. Repartition only after both OS paths work.

## Additional verified BSP-only provider capability (inactive)

- Original minimal ASL CPU0 UID0 DSDT, iASL 20230628 compile 77 bytes, 0 errors/warnings. No power/reset methods or fake devices.
- `g973f_up_acpi_builder.h` constructs a coherent RSDP/XSDT/FADT/MADT/GTDT/DSDT in one 4 KiB page. Only the observed BSP is enabled. Exact ordinary DT GIC and timer resources; no PSCI, parking, hypothetical CPUs, sleep/reset advertisement or protected access. PPTT is omitted rather than claiming unverified cache topology. This is a minimal standard description, not proof Windows will boot.
- `g973f_gic_owner_snapshot.h` accepts the already-captured banked GIC target observation from a genuine existing owner and checks one-hot lanes plus exact BSP/resource identity. 26 synthetic owner cases pass. The current U-Boot source has no caller/owner supplying this data, so it remains inactive.
- `g973f_up_acpi_prepare.c` actual AArch64 compile RC0 against quiet U-Boot flags, static ACPI ABI assertions, one retained standard EFI_ACPI_RECLAIM_MEMORY page; refuses a second allocation or cleanup while any configuration table refers to the page. No registration/dispatch callsite. Host synthetic composition and rejection tests pass. iASL disassembles FADT/MADT/GTDT/XSDT/DSDT, RC0; RSDP is not a standard ACPI table input to iASL, separately checked both checksums and pointers.
- Kconfig-only test on copied exact config: enabling documented DRIVER_GICV2 selects IRQ only; ACPI, PSCI and multientry remain disabled; EFI Loader/BootManager stay enabled. Active config/autoconf hashes unchanged. The ordinary driver implements DT interrupt translation and optional GICD description, not board GIC initialization or CPU target capture. Separate hidden GICV2 startup path is not a proven compatible owner; no activation.

## Mu fallback

Recovered #115 compiles its ordinary GIC owner and Windows ACPI BDS path with ENABLE_SECUREBOOT=1 and normal SecurityStub/ImageVerification libraries. Runtime SecureBoot state never measured for this offline build. Standard DtPlatformDxe is in DSC but its driver and RAW DTB are commented out in FDF; it chooses a global early DXE DT/ACPI preference, not per-selected OS. Default loader copies a DTB from a dedicated FV section. Current physically working Linux EFI payload manifest reports both Image and systemd-boot lack embedded PE signatures; the verified package signature is a different mechanism. No current legitimate accepted Linux exact EFI artifact under Mu policy. Keep trust policy unchanged, preserve Linux, and do not claim a common boot or repartition until both OS paths work.

# Windows diagnostic continuity for future consolidated boot

This stage does not edit BCD, enable boot debugging, change firmware trust,
or write any physical partition. Linux remains the working native OS.

## Before control transfer

Retain the existing sanctioned Mu prehandoff WOA_LOG report and exact format
only in the source/build that actually implements it. The current quiet
U-Boot common-source candidate does not prove that Mu report writer exists
there; do not pretend stdout is a persisted report or add new arbitrary
device writes. The ordinary U-Boot EFI execution path reports standard
loading/return statuses and uses the existing EFI image verification.
Future logging may record time, selected ordinary boot option, exact path,
descriptor readiness, protocol statuses, LoadImage and StartImage return
status when available. If Windows takes control and does not return, no
return status exists. Preserve the existing normal Linux route.

## Actual Windows OS log, once valid target BCD exists

Microsoft documentation:
https://learn.microsoft.com/en-us/windows-hardware/drivers/devtest/bcdedit--set
https://learn.microsoft.com/en-us/windows-hardware/drivers/devtest/bcdedit--enum
https://learn.microsoft.com/en-us/troubleshoot/windows-client/performance/windows-boot-issues-troubleshooting

Use the future exact target's isolated BCD store, enumerate actual OS loader
GUID (not Boot Manager, not the laptop's {current}), preserve a backup,
and enable only documented bootlog on the exact loader entry. Re-enumerate
that store and verify actual target device/path/OS device values. The
ordinary boot log is Windows\Ntbtlog.txt when Windows can create it. If
Windows reaches userland, ordinary event logs and startup repair reports
are additional evidence. No bootlog file before kernel/storage access
does not identify the cause and is not proof the loader was never entered.

## Present limitations

The current ARM64 Exynos split-PnP StorPort candidate linked offline, but
has deliberately no real platform owner, no compatible signed deployment
INF/CAT, and native Windows UFS runtime is not proven. Independent audit
identified normal StorPort stop/restart lifecycle work. The exact equal
50GB Windows NTFS image is only a prepared offline file. Per-selected
FDT/ACPI route integration has no real board provider registered.
Therefore no Windows boot/driver log is claimed. Exact source-only compile
or standard firmware prehandoff statuses remain separate from OS-side
logging. No signature bypass/test-signing, no arbitrary memory probing.
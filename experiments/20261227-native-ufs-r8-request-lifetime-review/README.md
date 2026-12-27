# StorPort request lifetime review only

This standalone review complements the separate PnP resource and OS-owned workspace reviews. It is not a storage driver. The WDK helper consumes only a live legacy SCSI_REQUEST_BLOCK in genuine StorPort per-request context, validates data-in length/direction and bounded scatter/gather accounting, aggregates counts/lengths and returns no address or list pointer. No register access, DMA submission, allocation/mapping of application buffers, DDI registration, media access, or hardware authorization is implemented. No fixed disk/LBA geometry. No-data, write, STORAGE_REQUEST_BLOCK and aborted requests are outside scope. A valid summary is not a grant or DMA aperture proof.

## Offline verification
- 32 pure arithmetic/lifetime assertions and 10 host-only actual-wrapper assertions passed with GCC and UBSan.
- Two ARM64 COFF objects compiled against verified SDK/WDK 10.0.26100.0 using Clang 19. Analysis-only PE linked with no entrypoint, one StorPortGetScatterGatherList import and one review export. This does not establish a working or signed driver. No hardware run.
- Host fixtures are deliberately incomplete stand-ins, not SDK headers and never part of actual WDK compile.

Run `./test-host.sh` on a Linux host with GCC and UBSan. To reproduce the separate ARM64 compile-only review, supply genuine WDK/SDK and MSVC include paths through environment variables in `build-wdk-review.sh`. Outputs are written exclusively under a caller-selected empty build directory. Never install or rename the review PE to SYS.

Missing prior lifecycle inputs: a genuine matching platform service and runtime ownership, permitted initial-D0/PHY/clocks/IRQ, driver-owned DMA, native per-request completion and stop/restart/drain with explicit durability, full signed matching package and physical validation. No fallback owner or platform calls are supplied.

Primary references: [StorPortGetScatterGatherList](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/nf-storport-storportgetscattergatherlist), [HW_BUILDIO](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/nc-storport-hw_buildio), [unsynchronized request preparation](https://learn.microsoft.com/en-us/windows-hardware/drivers/storage/unsynchronized-hwstorbuildio-routine), [StorPort lifecycle](https://learn.microsoft.com/en-us/windows-hardware/drivers/storage/life-cycle-of-a-storport-driver), [SRB processing rules](https://learn.microsoft.com/en-us/windows-hardware/drivers/devtest/srbprocessing-rule-set--storport).
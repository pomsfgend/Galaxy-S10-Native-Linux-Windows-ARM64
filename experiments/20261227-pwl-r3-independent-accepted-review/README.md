# R3 independent source-only review

Three narrowly reviewed changes; no working OS claim, no physical deploy, no new GIC register access or owner, no signature/trust changes. External archive SHA256 6f7c65010a6f96a78474d23b1508bbed2609906fe1ef6ba15112462245303bc6; external test claims are not independently replayed.

* Selector: MIT; exact UP template validation and legacy DSDT pointer zeroing above 4GiB. Actual full ARM64 PE and 96 existing host cases plus 19 exact local template cases passed. The included `acpi111.h` is **synthetic** host-only data, not a real firmware table; public GIC bases from Exynos9820 DT are model-level constants, not private IDs. Do not deploy it.
* U-Boot: GPL-2.0-or-later per original file; ordinary EFI configuration list exclusivity only. Actual AArch64 compile, 10 host cases passed.
* Mu: preserve original root license notices; existing UPIU response identity check only, intended on top of earlier submission lifecycle delta. 3 actual ARM64 translation-unit compiles and 7 host cases passed. No DMA/controller retirement claimed.

Fixtures compile with standard host C compiler (`cc -std=c11 -Wall -Wextra -Werror file.c -o test`). No binaries, device logs, raw recovered templates, private partition profiles or local paths included. Actual Windows native owner, real GIC/timer and handoff remain unresolved.

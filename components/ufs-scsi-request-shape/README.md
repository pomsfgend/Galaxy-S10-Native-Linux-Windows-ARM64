# Minimal isolated SCSI block request-shape validation

This is original project code, not copied from a vendor driver. It contains no controller I/O, device access, Windows kernel callbacks, write admission or permissions. It never submits a command, modifies storage or changes security settings. A shape-valid write is not authorization to write. The existing G973F no-owner policy stays separate and unmodified.

The prior G973F 33/33 write-admission fixture tests exercise LBA boundaries and synthetic ownership proof flags; split-PnP candidate refuses device start. Neither test fixture covers exact CDB byte-length, transfer-length consistency and direction as an independent module. This module is deliberately isolated and conservative.

Supported plain SCSI READ(10), WRITE(10), READ(16), WRITE(16) syntax, decoding only LBA and count. Checks exact CDB size, ordinary 512/4096-byte logical sectors, finite geometry, expected direction, subtraction-based nonwrapping LBA range, uint32 SRB-size multiplication, exact data length and caller maximum-transfer limit. For transfer count zero, with zero data length and compatible direction, returns NO_TRANSFER and consumes no block. No access to transfer buffers. Clears output on all non-valid results. FUA/DPO/protection/group/control flags are rejected as unsupported rather than silently ignored; other SCSI commands (e.g. flush) are outside this helper and need full separate semantics before a runtime driver could be ready. Successful shape validation does not imply real UFS hardware or device support.

Tests: 44/44 PASS with GCC 14.2 C11 strict warning/error flags; separately 44/44 PASS with UndefinedBehaviorSanitizer (no diagnostics). ASan/LeakSanitizer combined runtime encountered cloud ptrace incompatibility, not counted as a pass. No WDK build or integration has been run for this new helper; standard C fixed-width types are chosen for ordinary portability. Existing MSVC link proof and normal INF/CAT/signing gap are unchanged.

Reproduce: cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror test_rw_shape.c -o test_rw_shape; ./test_rw_shape
UBSan: cc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -fno-sanitize-recover=all test_rw_shape.c -o test_rw_shape_ubsan; ./test_rw_shape_ubsan

Primary references:
- https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/ns-storport-_scsi_request_block
- https://learn.microsoft.com/en-us/windows-hardware/drivers/storage/storport-s-srb-interface-with-the-storage-class-driver
- https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/ns-storport-_port_configuration_information
- https://t10.org/ftp/t10/document.05/05-344r0.pdf (primary T10 draft, READ/WRITE transfer-length semantics; no reproduced text)
- https://learn.microsoft.com/windows-hardware/drivers/dashboard/driver-signing-offerings

No real device identifiers, paths, serials, secrets, proprietary source or binaries are included. Fixtures are synthetic.

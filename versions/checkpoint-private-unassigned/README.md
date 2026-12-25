# Unnumbered integration checkpoint: original isolated validation

This preserved candidate archive has no numbered build log proving an exact build association. Selected original pure components are recovered byte-for-byte; see [manifest](../isolated-source-files-1700.csv).

- [ACPI root validation header](acpi-root-validation/acpi_root_contract.h) and [original test](acpi-root-validation/test_acpi_root_contract.c): checksum, table length, discovery, and bounds validation using a caller-supplied callback. No direct MMIO, page map change, hardware I/O or trust-control modification. The test uses an in-memory synthetic ACPI fixture.
- Other selected telemetry, GNSS framing and power-plan files are identical to the already preserved [checkpoint 1700](../checkpoint-1700-builds-077-078/README.md), so canonical copies are reused rather than duplicated.

The mixed archive contains unreviewed hardware code and other materials that are not copied here. Original isolated project source has no provided general software licence; [LICENSES](../../LICENSES.md) and [UPSTREAM](../../UPSTREAM.md) preserve attribution and scope. No new firmware compilation or device test is claimed.

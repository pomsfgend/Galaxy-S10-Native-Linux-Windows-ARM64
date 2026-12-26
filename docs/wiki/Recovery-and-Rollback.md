# Recovery and rollback principles

This is experimental software, not a universal firmware or recovery solution. No unverified partition layout, bootloader write, credential/security bypass, or other-model flashing recipe is published.

## Before testing
- Keep an independently recoverable current profile and verified backups of relevant data. Preserve existing recovery and working Linux entry.
- Verify exact model/revision, version-specific manifests and source provenance. Separate an offline candidate from a proven hardware result.
- Keep a clear recovery route using supported tools or documented vendor procedures. Do not make irreversible changes without an established recovery plan.

## If a test fails
1. Stop repetitive reboot cycles or competing changes. Note the last visible stage/error and selected profile.
2. If available, return through the existing known-good boot/recovery profile; avoid speculative modifications or other-device images.
3. Save relevant diagnostic summaries before retrying. Report the exact version, symptoms, and reproducible observation in an Issue after redaction.
4. Restore the last verified configuration only via an established version-specific documented method. If none exists, ask for assistance rather than improvising writes.

A successful backup checksum proves backup integrity, not a complete hardware recovery test. A source build or an image checksum also does not prove deployment safety. This page is guidance, not a step-by-step installation or bypass tutorial.

[Reporting guide](Logs-and-Reporting.md) · [Known version evidence](Version-History.md)

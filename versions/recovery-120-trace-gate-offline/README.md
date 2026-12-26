# UEFI #120 — selected Windows trace gate correction

**Post-build update (26.12.2026):** Physical BOOT prefix and full partition readback match. Windows image #41 and canonical BCD verified, Recovery unchanged; neither OS startup in the new kit tested. [Sanitized final kit](final-physical-kit-receipt.json). The source/compile record below retains its earlier offline status.

Exact isolated #119 base. Before physical installation, an offline audit identified invalid trace tags (4496–4501) outside the bounded ring range 1–255, preventing required nonempty prehandoff persistence. #120 uses reserved tags 200–205 with compile-time range assertions and a new R120-*.TXT/.BIN report prefix. No prior literal tag collision; bounded ring unchanged. The ordinary boot admission, BCD/GPT/BootMgr binding and Linux v9/Semco routes remain unchanged.

Actual host fixture reproduces old tag rejection; corrected path TraceBegin → push → snapshot → bounded persistence passes with five prehandoff records and one return record, CRC, distinct log pairs, collisions, exact log-volume geometry, absent log and flush failure. Decoder validates mock traces and refuses bad header, truncation and corruption. Two changed ARM64 translation-unit compiles RC0; full isolated build verified 63 PE and structural BOOT pass (2,465,792 bytes, SHA-256 09af75d7da86432492810884365934d1c85e3719635d7607e3acdc02adf96e2b).

Physical #119 was not written. #120 is built offline; physical deployment and device boot pending. This does not establish hardware log-volume visibility, actual Windows EFI admission or runtime UFS. Device-bound profile headers and private profile hashes, raw firmware, mock binaries, actual logs and keys excluded. Source fixture and decoder test references retained for review; test binary fixtures and generated profile intentionally omitted. See exact source checksums and sanitized results.

[Previous checkpoint #119](../recovery-119-qualified-bcd-offline) · [Project progress](../../PROJECT-PROGRESS.md)

# R3: independent kernel reproducibility review

[Русский](README.md) · [Source build guide](BUILD.en.md)

**Date: 27 December 2026. Offline verification only.** [Public GitHub Actions run 52122651426](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426) completed successfully; [pinned candidate source revision](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/commit/b6c02373873b77c5603f7e93030c09bd004d7fcf). The durable local copy of the official ZIP was verified against its full checksum. This is an independent SM-G973F Linux v9-R3 candidate build, not a new successful device boot.

| Artifact | Size, bytes | SHA-256 |
|---|---:|---|
| GitHub Actions ZIP | 48,243,478 | `ad9b78f58f417f9b35442407e77a6812d3e2e332c13580ef20058ad978045814` |
| Image (local) | 39,430,656 | `64034352ed13863c64b02b695bbf5595f7aebb15f55b1ae3354ba6a1bd373ead` |
| Image (GitHub) | 39,430,656 | `fbd20bbb2cc494962f4917766a9f8acdb61eaf2f3fb681daa67350b194a03c45` |

Cloud archive recheck: seven ZIP entries, 6/6 manifest hashes, 68 safe tar entries. All 24/24 compressed modules were decompressed and checked for SHA-256, ARM64 ELF, BTF, CRC and vermagic; 1400/1400 imported CRCs match 13,292 exported symbols.

Streaming byte comparison of the two equal-size Images found exactly 88 differing bytes in 14 contiguous spans. Mapping against the local vmlinux offsets and parsing the embedded CPIO attributed all observed differences to metadata:

| Cause | Differing bytes |
|---|---:|
| Three GNU build IDs (kernel, vDSO, vDSO32) | 60 |
| Build date/time in linux_banner and init_uts_ns | 16 |
| Three ASCII mtime fields in the default embedded CPIO (dev, dev/console, root) | 12 |
| **Total** | **88** |

No differences were observed in executable sections, BTF, CRC tables or the remaining Image content. This does not establish full source-tree equality, equality of all module outputs between the two builds, or bit-identical whole kits. The cloud candidate has not been admitted or installed on the phone; the separately verified local kit remains selected. This comparison does not establish hardware functionality or Windows boot.

Related [source correction review](../r3-provider-review-20261227/README.en.md). Only the review summary is published here, without kernel/firmware binaries, private logs or device data.

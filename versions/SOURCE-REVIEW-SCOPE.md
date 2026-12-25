# Source review scope and remaining material

This review is a curated preservation of independently readable historical project source and tests, not a reconstruction of every firmware image, nor a statement that all files in mixed archives are redistributable.

## Verified inventory

- The seven preserved DIAG53 checkpoint archives contain 1,391 total member records; 822 source/patch records (counting repeated files). Earlier CRC/manifest validation is documented in [SOURCE-RECOVERY](../SOURCE-RECOVERY.md).
- A metadata-only final pass on the two largest checkpoint sets selected experiment C/H entries outside reference, vendor/raw-source, patched-platform and native hardware-driver directory groups: 189 records in checkpoint 1700 and 129 in the unnumbered integration checkpoint (318 total, not unique).
- The two additional manifests from these same checkpoint sets map 34 and 22 records respectively. They preserve 20 and 11 unique new source/test files, with 14 and 11 duplicate records referencing canonical files. These 56 are exact member records, not an assertion that all 318 are independently releasable. 262 records from the metadata shortlist are not selected in those two manifests; some overlap other reviewed subsets or are repeated mixed files.
- The final content review read 17 C/H files, accepted 11 (22 archived records), and deferred 6 (3 direct-controller read/measurement/provider files and 3 network/backend files combining raw MMIO/register access with firmware asset checks). No new test runs or build claims.

## Why other files remain private

- Entire upstream third-party trees and raw Samsung/downstream source copies are not republished through this curated source collection: linked public references and license information are retained instead; an exact license-and-notice review is still required for any desired upstream redistribution.
- Source that directly manipulates controllers, clocks, rails, board ownership, protected audio routes, USB/Type-C host electrical behavior, memory mapping, raw storage/firmware and low-level access control is mixed with experimental code. It was not included merely because it compiled or has a host test. Its private provenance is retained in the original archived material.
- Binary firmware, proprietary assets, unlicensed stock audio/firmware data, secrets, device-specific raw reports, credentials, protected resources and private logs are not included. Earlier archive packages remain private and the complete original build source chain #92–111 was not recovered.
- Self-contained ordinary sources reviewed and approved for the historical subset are supplied as actual files, not only documentation. The catalog and manifests indicate exactly which files this means. No new project-wide license grant is asserted; third-party original notices are preserved where applicable.

See the [version index](README.md), [source index](../SOURCE-INDEX.md), [history](../HISTORY.md), [licenses](../LICENSES.md) and [upstream](../UPSTREAM.md).

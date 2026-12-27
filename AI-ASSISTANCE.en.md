# AI assistance in development
[Русский](AI-ASSISTANCE.md)

**Project author and maintainer: [pomsfgend](https://github.com/pomsfgend) (pseudonym g2gb2b).** AI was employed throughout development as an assisting tool: primary-source research, compatibility analysis, source candidates and tests, builds, diagnostics, documentation and summaries. Model responses do not replace decisions or physical hardware validation.

| Tool / model | Recorded role |
|---|---|
| ChatGPT / Dot / Codex, including sessions identified by the user as Astra 6.2 | Main assistance with research, source candidates, automated local builds and checks, and GitHub documentation. Independent user-operated ChatGPT sessions also provided findings and local artifacts for review. Published checkpoints contain verified results, not model guarantees. |
| Kimi | Research reports on source references and hardware compatibility (including Wi-Fi and Windows references), reviewed during later work. No claim of authorship of a completed driver or successful boot. |
| Qwen | Reports and parallel analysis of source, drivers and compatibility. The user also ran a local Qwen environment; its work was interrupted by usage limits and is not considered a finished implementation. |
| DeepSeek | User-provided research reports (including a follow-up answer), consulted as reference material for verification. No independently completed hardware result is confirmed. |
| Claude Code | Research into graphics, exact panel sources, regulators, DSIM/PHY and DSC. The session reached its usage limit; no final completed Claude patch was found. Later candidates were checked independently and are not attributed to Claude. |
| Grok, Astra 6.3 | Discussed or considered for additional prompts; no independently verified source or hardware contribution is established. |

Model names reflect labels of user tools used or discussed, not a laboratory comparison of versions. Private conversations, internal reasoning, personal data, unpublished logs and unauthorized third-party material are not published. Model assertions are hypotheses until independently checked against sources; compilation/unit tests and physical validation are separate stages.

Verifiable material: [history](HISTORY.md), [source index](SOURCE-INDEX.md), [upstream](UPSTREAM.en.md), [Mu reproducibility](build/mu123-reproducibility-review-20261227/README.md), [Linux source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux), [Windows experiments](experiments). Upstream copyright and file-specific source terms remain applicable regardless of the preparation tool ([LICENSES.en.md](LICENSES.en.md)).

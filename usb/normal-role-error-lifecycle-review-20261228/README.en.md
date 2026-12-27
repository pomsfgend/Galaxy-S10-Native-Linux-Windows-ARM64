# SM-G973F MAX77705 normal role-error lifecycle — R3 offline review

[Русский](README.md) | [Verification summary](verification.json) | [GPL-2.0](GPL-2.0)

Source-only review; not enabled, installed, or a working dock/USB3/HDMI claim. Current R3 USB2 peripheral configuration is untouched.

- Exact upstream [MAX77705 Type-C source](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/3c88d66b0f23c859a90a9272a921feee711a1d48/drivers/usb/typec/max77705-typec.c), commit 3c88d66b0f23c859a90a9272a921feee711a1d48, blob 32074c3173a1e908584df898396aea3094412bdb. The review patch retains GPL-2.0 and upstream attribution.
- Standard [USB role-switch class](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/roles/class.c#L75-L96) may treat missing handles as a successful no-op. The [DWC3 role implementation](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/dwc3/drd.c#L450-L501) accepts a request separately from its asynchronous completion.
- The [review patch](0005-max77705-normal-role-errors-review.patch) requires the actual role-switch supplier handle, preserves missing/error/deferred probe outcomes, records the existing data-route error and does not submit a role switch after that failure, and reports ordinary role request/detach errors. Observed Type-C role remains separate from controller readiness. No new firmware commands, hardware writes, power roles, CC overrides or USB role forcing.
- Exact forward/reverse source check and 16/16 native host fixtures passed. Later independent ARM64 selected-module compile/link completed: strict MODPOST, BTF, exact R3 vermagic, 67/67 CRC imports, no change to the four pinned baseline artifacts. The module itself is not distributed or activated.
- Actual supplier graph/ownership, successful controller role and USB enumeration, negotiated sink budget, physical connector/PHY, charging and HDMI remain independent hardware gates. No DT or CONFIG changes in this review, no physical proof of dock, no claim of operation with damaged CC lines.

The verification summary deliberately contains no private logs, device IDs or local paths.

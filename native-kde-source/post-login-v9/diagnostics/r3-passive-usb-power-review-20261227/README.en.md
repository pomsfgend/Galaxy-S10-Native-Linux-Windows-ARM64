# R3: additional passive USB, dock and charging observations

[Русский](README.md)

A separate addendum to the [public v2 diagnostic runner](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/c213e10ddbd9aa70c47496ecb53f652bdba97467/native-kde-source/post-login-v9/diagnostics/r3-runner-review-20261227/s10_auto_run.py) for SM-G973F/Exynos 9820. The existing USB helper and power/battery stage remain unchanged. The new function reads ordinary sysfs observations only: Type-C orientation, PD revision, UDC state, aggregated USB speed counts without device identifiers, and bounded numeric/enumerated MAX77705 power_supply values. It does not emit serial numbers, device labels or device paths. Missing and invalid readings are distinct from numeric zero.

Advertised PDO maximum current, configured charge limit and current_now do not establish the same physical quantity. Functional dock/HDMI and actual charging rate are not proven by this check. No role changes, scanning or sysfs writes are performed.

Offline fixture check: in a separate copy of the exact public base source, verify SHA-256 using [source-proof.json](source-proof.json), apply [the patch](usb-dock-details-runner.patch) to the copy (git apply --check, then git apply), and run `python3 test-usb-dock-details.py` in Linux beside the resulting s10_auto_run.py. Do not replace the active runner or real reports. The earlier private candidate passed 8/8 additional and 28/28 existing mock checks. Exact patch context and transformation of the public base were independently checked; the public variant's fixture execution was not repeated. Source review only, not an installer. Not installed or physically verified. See the [original diagnostic review](../r3-runner-review-20261227/README.en.md) and [adjunct review](../r3-runner-adjunct-review-20261227/README.en.md).

Project-authored source is published for review with project permission; a general project license has not yet been announced.

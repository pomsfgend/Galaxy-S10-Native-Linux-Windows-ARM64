# G973F USB2 dock, extcon-owned role review (not deployed)

Exact current source baseline: Samsung Galaxy S10 SM-G973F, beyond1lte, omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c plus local v9 integration. Upstream: https://github.com/omnipha/linux-samsung-s10-exynos9820 . Original device DTS copyright (c) 2026 chiffathefox and SPDX GPL-2.0 OR BSD-3-Clause; this small source patch preserves that licensing and attribution.

The shipping review baseline is peripheral/high-speed USB2. The existing standard MAX77705 extcon producer determines actual attached sink/negotiated host data-role and successful USB route. This separate source candidate uses existing DWC3 extcon notifier for provider-owned USB2 data-role selection; no manual Type-C role write, forced VBUS/PD, security bypass, mux changes or USB3 mode assumption. It is not enabled in the project/device. Generic DWC3 host lifecycle has power/PHY dependencies; actual board provider must be verified before any hardware test. A damaged CC path cannot be repaired by an OTG UI setting.

Offline `git apply --check` RC0, baseline and candidate DT compiler RC0, 372 nodes unchanged, 1565 equal properties and 126 phandle-reference renumberings; the only semantic changes are DWC3 mode, extcon reference and phandle assignment on existing provider. No hardware run. Do not select this DT from a boot menu or treat it as install-ready.

The separate passive shell report reads ordinary sysfs values only; no role writes, scans, raw I/O or private identifiers. Six fixture tests passed on host. The observation wrapper shows three bounded phases for an ordinary externally powered dock (before attachment, after attachment, after removal), records only local reports. No fake 15-minute timer; a future timeout requires a proven Type-C role owner and standard return-to-default semantics. Read-only results do not prove physical role-switch capability. USB-C HDMI DP Alternate Mode additionally requires real partner negotiation and valid PHY/mux/output ownership; not implemented here.

Primary references: https://docs.kernel.org/admin-guide/abi-testing-files.html (USB role switch/Type-C ABI), https://docs.kernel.org/driver-api/usb/typec.html, https://docs.kernel.org/driver-api/usb/typec_bus.html. The role-switch sysfs control is documented for non-Type-C ports; Type-C must use the connector ABI.

Only source, synthetic proof and offline DT receipts. No compiled DTB, OEM blobs, raw device logs, device IDs or private paths. The original source and the running kernel are unchanged.

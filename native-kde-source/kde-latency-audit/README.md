# Short interactive hardware latency audit (source-only)

**Exact reference:** Samsung Galaxy S10 SM-G973F, cf43bd497a47-fhandle kernel, native KDE 6.8.4 / Panfrost. The owner still reports conspicuous lag after the normal animation/blur preset. This tool is a new diagnosis, not a performance tweak.

## Actual earlier measurements, not an interactive benchmark

| Metric | Before | After preset |
|---|---:|---:|
| KDE animation factor | 1 | 0.5 |
| Blur loaded/active | yes/yes | no/no |
| CPU busy, 3-second quiet sample | 3.0% | 2.8% |
| CPU iowait | 0.0% | 0.0% |
| Available RAM (KiB) | 5,569,956 | 5,536,796 |
| CPU policy0 start→end (MHz) | 1950→442 | 442→442 |
| CPU policy4 start→end (MHz) | 1508→507 | 507→507 |
| CPU policy6 start→end (MHz) | 1378→1248 | 1664→520 |
| GPU devfreq endpoint rate | 156 MHz / 156 MHz | 156 MHz / 156 MHz |

Actual GPU devfreq **is present**, simple_ondemand, six available frequencies 156–433 MHz; endpoint samples all 156 MHz during quiet testing do not prove a fixed rate under interactive load. KWin actual renderer is Mesa Panfrost Mali-G76 MC12 OpenGL ES 3.1; no software renderer regression observed. Total RAM 7,598,728 KiB, swap absent, load-average near 0.2. The previous report shows actual UFS G3/L2 link, but no measured application I/O latency or live throughput. FPS, presentation timing and touch timing were not measured. Current scanout remains firmware simple-framebuffer fixed 1440×3040@60, separate from the render device.

## What this captures

Use normal logged-in Plasma account and the existing diagnostic reports directory. A launcher starts the passive 20-second collector in Konsole and retains its output. The three stage prompts are relative to the collector start, not a physical touch timestamp. No synthetic workload, package installation, root access, GPU profile activation, sysfs writes, governor/voltage/thermal changes or network transmission. Only a new/replaced local JSON report is written; existing reports are not read by this tool. The launcher path refers to the reference Arch Linux ARM default account arrangement, adjust only to the actual normal user's diagnostic directory.

If desired, film the phone screen and finger using another camera. Record from before clicking the launcher; then 0–4 s quiet, 4–9 s normal menu open/close, 9–14 s open Dolphin or System Settings once (or switch to an existing app), 14–20 s scroll or press keys in an empty local field. Do not expose passwords or personal content in the recording. Keep the same actions for any subsequent comparison. Returning to the held Konsole window shows the local result:

`~/.s10-diagnostics/reports/latency-audit.json`

Per one-second interval: aggregate and per-core CPU busy/iowait, cpufreq policies and GPU devfreq, memory and pressure-stall deltas, completed read/write byte and queue timing counters of the root filesystem backing device and, where resolvable, its parent disk. Every two seconds, only whitelisted application process CPU accounting and newly detected normal app start events. PIDs and command lines remain internal and are not serialized. First/last devfreq residency snapshots use existing read-only status; existing KWin DRM fdinfo may contain approximate counters if already available, but we do not enable profiling or open a GPU handle. KWin renderer fields are filtered. Collector CPU seconds are reported so diagnostic overhead can be judged. Review output before sharing.

Process appearance is not first painted window. No process event can be assumed when an app is already running. A missing counter means unsupported/inaccessible, not zero. FPS or direct touch-to-photon timing requires a separate actual presentation measurement or the video frame sequence; this script does not estimate it from CPU load or frequency.

## Interpretation and next engineering step

- GPU: if interactive menu/scroll remains jerky while the selected OPP never changes, first correlate actual residency with the active workload (existing counters when present); inspect normal governor inputs and clock provider errors, do not force rates. Current exact cf43 DT expressly leaves GPU voltages to ACPM and excludes higher vendor rates until measured cooling support. Panfrost explicitly tolerates the absent optional direct regulator; devfreq is created normally. The ACPM clock code returns cached successfully requested rate, not an independent hardware counter.
- CPU: high single-core and KWin/plasmashell usage during slow animation may be a bottleneck even if aggregate CPU low. The real sysfb plane update calls CPU-access and damage-region blits into the firmware framebuffer. Full-frame 1440×3040×4 is 17.51 MB, hypothetical full damage at 60 Hz about 1.05 GB/s; actual damage coverage and bandwidth are unmeasured. This is a credible display-path hypothesis, not proof. Existing disabled native DECON work is a separate engineering path requiring legitimate runtime ownership and resource validation, not a tested mitigation.
- Storage: correlate app-only stalls with pressure and completed block request latency. The link's advertised mode and zero idle iowait do not establish interactive I/O performance. Completion averages are coarse counter estimates, not process latency; root and whole-disk figures overlap and must not be added.
- Memory: available RAM was ample in short quiet samples; active pressure evidence is required before changing swap/cache or services.
- If video timing shows delay while none of these counters explains it, investigate ordinary KWin presentation path and input event-to-render tracing using supported interfaces. Do not change clocks or disable protections merely to make numbers rise.

## Primary sources and provenance

- Exact [Omnipha cf43bd49 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c): [Exynos9820 clock-only GPU OPP DT](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi), [Panfrost devfreq initialization](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost/panfrost_devfreq.c), [Panfrost fdinfo](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost/panfrost_drv.c), [ACPM clock](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk-acpm.c), [sysfb plane update](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/sysfb/drm_sysfb_modeset.c).
- Linux reference documentation: [/proc/stat](https://docs.kernel.org/filesystems/proc.html), [CPUFreq](https://docs.kernel.org/admin-guide/pm/cpufreq.html), [block counters](https://docs.kernel.org/block/stat.html), [PSI](https://docs.kernel.org/accounting/psi.html), [DRM client usage](https://docs.kernel.org/gpu/drm-usage-stats.html). The exact kernel source notes Panfrost engine/cycle counters are approximations and exposed only with profiling already enabled. No activation.
- [KWin 6.8.4 ordinary D-Bus interface](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/org.kde.KWin.xml). This audit uses filtered supportInformation only; no documented frame timing from that query.

The script and mock test are original project source, no additional license grant asserted here. AST and pure-result fixtures PASS (CPU, counter-reset rejection, devfreq residency, block counters, phase durations, missing metrics); no actual active phone result yet. Raw previous receipts, logs, personal video and hardware IDs are not included.

# Galaxy S10 KDE performance preset — offline review

**Target:** exact native Plasma session of SM-G973F, KWin 6.8.4 / KConfig 6.33.0 / libkscreen 6.8.4. Existing hardware report: Mali-G76 MC12 Panfrost OpenGL ES 3.1 Mesa 26.3.3, actual hardware renderer; simple-framebuffer scanout reports only 1440×3040@60, scale 1.8, geometry 800×1689, no custom modes, VRR incapable. No FPS measured. The low GPU clock and display artifacts are separate driver issues; effects changes cannot repair native DECON or guarantee performance improvement.

## Exact ordinary preference changes

- `kdeglobals [KDE] AnimationDurationFactor=0.5` if the existing value is slower than 0.5. This is a supported KCM slider value; existing faster preference is preserved. Shorter animations reduce presentation delay but are not a claim of improved physical touch latency.
- `kwinrc [Plugins] blurEnabled=false` **only if** the actual session reports blur loaded AND active. Blur uses multiple texture render passes; on a 4.38M-pixel simpledrm output with constrained GPU clock avoiding this effect is a sensible reversible test. No other effect, touch/layout preference, brightness, resolution, refresh, thermal or power settings are changed.

Primary sources, exact tags/commits:
- [KWin 6.8.4 KDE globals animation schema](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/kcms/animations/animationskdeglobalssettings.kcfg) and [slider values](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/kcms/animations/ui/main.qml).
- [Blur default metadata / implementation](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/plugins/blur/metadata.json), [render passes and active condition](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/plugins/blur/blur.cpp), [effect config key mapping](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/effect/effectloader.cpp).
- [Normal effect state D-Bus interface](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/org.kde.kwin.Effects.xml), [ordinary KWin reconfigure API](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/org.kde.KWin.xml), [KConfig 6.33.0 kwriteconfig notify](https://github.com/KDE/kconfig/blob/085a778bd4d29d1d9b059bef3c99b865e48475b3/src/kreadconfig/kwriteconfig.cpp).
- [libkscreen 6.8.4 actual mode/scale selection implementation](https://github.com/KDE/libkscreen/blob/75c95403e97e1e2d90eefadcee4bf3a064ab6039/src/doctor/doctor.cpp): `setMode` accepts only an advertised output mode, `setScale` changes the logical scale separately. Existing fixed single mode cannot offer additional physical resolutions or refresh rates; no fabricated custom mode. Scale stays 1.8 to preserve touch mapping and layout.

## Use in actual logged-in Plasma session (after owner approval)

- `python3 g973f-kde-performance.py` — read-only baseline: one 3-second `/proc/stat` CPU delta, two CPU policy/devfreq read-only samples, memory/load, filtered actual KWin renderer, KScreen mode/scale and exact two preferences/effect state. No load or synthetic FPS.
- `python3 g973f-kde-performance.py --apply` — performs the same baseline, then only eligible preference changes via `kwriteconfig6 --notify` and normal KWin reconfigure; verifies config and runtime blur state, records before/after metrics. It never restarts KWin, changes a service, writes sysfs, or manipulates display resolution.
- `python3 g973f-kde-performance.py --rollback BACKUP_DIR` — restore only exact scoped backup files if they have not been independently changed since preset; otherwise stop, avoiding overwriting unrelated preferences. The path is reported by the apply receipt. Backup is private in the user's state directory; do not publish those config files. Partial failure only permits rollback of changes with verified after-state; an unverified concurrent change requires manual review.

Actual KWin session state should be checked when applying (old hardware report has renderer/mode but not these current keys). Baseline numbers are measured, not expected gains. The user can compare the same menu opening/closing and touch interactions before/after without additional workloads. There is no FPS claim.

**Test status:** host-only mocks executed and passed. Actual KDE apply/runtime test pending (this offline folder did not touch the phone).

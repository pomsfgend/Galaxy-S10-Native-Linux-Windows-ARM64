# R3: modest KDE animation trial

[Русский](README.md)

**Optional source candidate; not applied to the phone.** R3 KWin 6.8.4 uses DECON and Panfrost; active 1440×3040@60 Hz is not measured FPS. Current animation factor and blur state were not recorded. An earlier staged shortcut used 0.5; its execution was not established.

The actual KDE KCM offers 4/2/1.5/1/0.75/0.5/0. This separate trial selects 0.75 only when the current factor is slower; already-faster preferences remain unchanged. Blur, theme, panel, native touch, scale, resolution, frequency and cooling remain untouched by default. It shortens supported animations, not proven scroll or frame-rate improvement. A separate blur trial is explicitly optional and must be eligible; disabling blur changes appearance and is not automatic.

On an existing Linux installation, as the ordinary logged-in Wayland user of the exact SM-G973F:
- `python3 g973f-kde-modest-trial.py` — read-only state and config SHA.
- `--apply-animation` — explicitly selected trial; native writer first works on a copy in isolated XDG_CONFIG_HOME without notify, requires **every unrelated byte unchanged**, verifies expected hash, backs up the original, then uses ordinary notify/reconfigure. A failed preview leaves live config untouched. No KWin restart.
- `--apply-blur` — separate optional optical trial, not together with the first.
- `--rollback <trial directory from output>` — restores exact original only if verified applied bytes still match. If concurrent changes or mismatch occur, stop without overwriting. Private backups are not public.

11 local fixtures passed; native KConfig preflight and physical operation remain untested. See [source-proof.json](source-proof.json). KWin's ordinary Show FPS can optionally be used for matched A/B observation; its own overlay affects rendering, and 60 Hz alone does not demonstrate 60 frames.

Primary sources: [KCM schema](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/kcms/animations/animationskdeglobalssettings.kcfg), [KCM values](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/kcms/animations/ui/main.qml), [Blur](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/plugins/blur/blur.cpp), [D-Bus](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/org.kde.kwin.Effects.xml), [KConfig CLI](https://github.com/KDE/kconfig/blob/085a778bd4d29d1d9b059bef3c99b865e48475b3/src/kreadconfig/kwriteconfig.cpp), [Show FPS](https://github.com/KDE/kwin/blob/0fc378024a1bc85c6105a347cba626e2e9051bb6/src/plugins/showfps/showfpseffect.cpp). Project-authored test code is published for review under project terms; no project-wide open license is declared.

# Actual active KDE latency diagnostic — 26 Dec

Source: private on-device report copied with SHA-256 `51abea21827912b95cd05c9d6e9c6b9a2ffad8347928e5b71e6d2a00783e7628`, 79,462 bytes; raw report not published. Duration 20.061 s, collector CPU 0.612 s. A separate same-session display-ownership report confirms card0 connected simple-framebuffer at 1440×3040, fb0 simpledrmdrmfb, card1 Panfrost; guarded native DECON not active.

| Phase | Samples | Average all-core CPU busy | Peak all-core CPU | Peak individual core |
|---|---:|---:|---:|---:|
| Idle | 4 | 1.93% | 5.12% | 12.62% |
| Menu | 5 | 6.81% | 16.22% | 28.71% |
| App | 5 | 4.77% | 11.79% | 30.39% |
| Scroll/keyboard | 6 | 6.13% | 17.63% | 41.58% |

The samples do not reveal sustained CPU saturation. Brief sub-second spikes are not excluded. KWin selected process interval peak 13.5% of one core, plasmashell peak 36% of one core, no new named app process observed (the action may have switched/activated already running apps). Active iowait 0; memory pressure stalls zero, I/O pressure totals approximately zero outside idle. MemAvailable 5,546,404–5,703,572 KiB. No completed disk reads in this particular session; root and whole-disk write counters overlap, about 720,896 bytes / five completed requests, 8 ms root write ticks/9 ms whole-disk write ticks. This is not a storage throughput or cold launch benchmark.

GPU devfreq is present with 50 ms polling and normal simple_ondemand, min/max 156/433 MHz. One-second samples 156 MHz until the last two scroll samples: 433 and 325 MHz. Reported residency delta in milliseconds: 156MHz 2896; 200MHz 168; 260MHz 56; 325MHz 196; 377MHz 0; 433MHz 1244. This totals 4,560 ms, **not the full 20-second interval**; do not infer utilization percentages, because residency accounting is incomplete for this session. Existing compositor DRM fdinfo engine counters were inaccessible/absent. No FPS, input-to-frame timing or window-ready measurement was captured.

Interpretation: GPU frequency changes under actual interaction, disproving a blanket fixed-156-MHz claim. No observed sustained CPU starvation, memory pressure or storage stall explains the reported lag. Actual current display ownership identifies the firmware framebuffer CPU/damage-blit path and separate Panfrost render device; this is a strong engineering hypothesis to investigate, not proof of exclusive cause. The exact cf43 kernel's sysfb update path maps buffers for CPU access and blits changed regions; native DRM scanout remains inactive. User reports smear/lag, consistent with need for presentation/input timing measurement, but panel response, display copy and compositor pacing are not separated yet.

Next: align external screen/finger video with interaction marks to quantify visible delay and skipped frames, then investigate normal native DECON ownership/scanout and compositor presentation path; no forced GPU/CPU rates or voltage changes. No further experiment is authorized by this report. Source links: [cf43 sysfb plane update](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/sysfb/drm_sysfb_modeset.c), [Panfrost devfreq](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost/panfrost_devfreq.c), [audit source](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/kde-latency-audit).

# R3: digital attenuation and speaker clarity

[Русский](README.md)

**Separate source candidate, not measured loudness.** Exact v9 snd_soc_s10_abox.vol_factor is bounded to 0x800000 (unity). Moving from 4194304 (−6.02 dB) to 8388608 (0 dB) only removes digital attenuation; it does not raise physical amplifier or DSP gain. transform-boot-options.py prints transformed copied arguments without writing; --rollback returns the prior value. No analog register or gain changes.

S10-speakers-clear-voice.json is a separate EasyEffects 8.3.3 output preset: five bands, −4 dB input, −2 dB sample-peak limiter, without boost/ALR or external sidechain. It aims at speech clarity, not maximum loudness. Import via Output → Import, back up prior preset, compare against bypass. Start at moderate volume in a physical test; do not stack 150% software amplification. Restore prior preset if unsatisfactory. Twelve local schema fixtures passed; loading the preset does not establish acoustic benefit. See [source-proof.json](source-proof.json). Check: python3 validate-preset.py. The argument-transform program retains existing MIT SPDX.

Primary sources: [exact omnipha kernel](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c), [EasyEffects v8.3.3](https://github.com/wwmm/easyeffects/tree/v8.3.3). schema-contract.json records extracted values and public source identifiers, not a copy of implementation. Project-authored preset/tests are published for review under project terms.

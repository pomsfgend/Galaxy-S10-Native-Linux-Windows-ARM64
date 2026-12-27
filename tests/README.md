# Тесты / Tests

> **Проверенный bootstrap / Verified bootstrap:** five host groups and both pinned branches checked. / Пять групп хостовых тестов и обе закреплённые ветки проверены. [Evidence / Отчёт](../build/verified-checkpoint.md).

1. **Host compilation:** [one-file bootstrap](../build/README.md) compiles four independent modules and integrated UFS fixtures, then executes Linux builder checks. [Verified checkpoint](../build/verified-checkpoint.md).
2. **Linux rebuild:** [autobuilder recipe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md), [baseline audit](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).
3. **Hardware acceptance:** [device preparation and tests](../docs/installation/README.md). Do not mark PASS until the physical device performs the requested operation.
4. **Report:** [REPORTING](../REPORTING.md), [Wiki logs](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki/Logs-and-Reporting), [4PDA thread](https://4pda.to/forum/index.php?showtopic=1132543).

RU: разделяйте сборку, тест с имитацией, реальное устройство. Для каждого теста: версия, шаг, ожидаемое/фактическое, PASS/FAIL/NOT TESTED, обезличенный лог.

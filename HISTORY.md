# Полная история 111 сборок Samsung-S10 / Full history of 111 builds

Источник: сохранённый журнал первого экрана проекта, 25.12.2026. 111 порядковых сборок, 102 скомпилированы, 8 завершились ошибкой компиляции, 1 смешанная. 124 записанных прогона (114 успешных, 10 неуспешных), 66 локальных записей проверки образов. 8 аппаратных отчётов, 5 сообщений о физических результатах без точного сопоставления образа, 3 подтверждения семейства DIAG, 95 без отдельного подтверждённого теста конкретной сборки. Во вложенных прогонах №64 есть дополнительные пользовательские сообщения.

Это журнал фактов, не инструкция прошивки. Технические строки сокращены только для удаления локальных путей, служебных идентификаторов и контрольных сумм приватных отчётов. Сведения компиляции и офлайн-проверок не являются аппаратным успехом; отсутствие доказательства не означает, что тест не проводился. Авторы внешних работ — [UPSTREAM.md](UPSTREAM.md), исходные снимки и ограничения — [SOURCE-INDEX.md](SOURCE-INDEX.md).

## English reading guide / Как читать журнал

Source: the saved first project-screen log, 25 December 2026. There are 111 numbered builds: 102 compiled, 8 compile failures and 1 mixed result. Recorded compilation runs total 124 (114 successful, 10 failed), with 66 local image-verification records. Eight hardware reports, five physical-result messages without exact image mapping, three DIAG-family confirmations and 95 builds without a separate confirmed test of that exact build are recorded. Nested runs in #64 contain additional user observations.

This is a historical record, not installation instructions. Technical excerpts are shortened only to remove local paths, private report checksums and service identifiers. Compilation and offline checks are not device success. Missing evidence does not establish that a test never occurred. [Upstream authors](UPSTREAM.md) and [source index](SOURCE-INDEX.md) describe attribution and source limitations. Later checkpoints are in [PROJECT-PROGRESS.md](PROJECT-PROGRESS.md).

Field labels and common evidence states in the historic entries are bilingual; the original Russian narrative and original technical log text remain preserved.

<a id='build-1'></a>
## Сборка 1

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Первый проход сборки UEFI: проверка зависимостей библиотек.
- **Ошибки / Errors:** ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [CryptoIndicatorRegistrationLib] is not found for module [VariableRuntimeDxe.inf], [CryptoIndicatorRegistrationLib] is:
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-23; 0:00:02; ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [CryptoIndicatorRegistrationLib] is not found for module [VariableRuntimeDxe.inf], [CryptoIndicatorRegistrationLib] is:
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Следующая попытка сборки после уточнения зависимости криптографии.

<a id='build-2'></a>
## Сборка 2

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Следующая попытка сборки после уточнения зависимости криптографии.
- **Ошибки / Errors:** ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [AuthenticodeLib] is not found for module [SecurityStubDxe.inf], [AuthenticodeLib] is:
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-23; 0:00:01; ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [AuthenticodeLib] is not found for module [SecurityStubDxe.inf], [AuthenticodeLib] is:
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Уточнение зависимостей проверки подписей образа.

<a id='build-3'></a>
## Сборка 3

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Уточнение зависимостей проверки подписей образа.
- **Ошибки / Errors:** ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [ImageSecureBootVerificationResultTableLib] is not found for module [SecurityStubDxe.inf], [ImageSecureBootVerificationResultTableLib] is:
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-23; 0:00:01; ERROR - Compiler #4000 from beyond1lte.dsc(...): Instance of library class [ImageSecureBootVerificationResultTableLib] is not found for module [SecurityStubDxe.inf], [ImageSecureBootVerificationResultTableLib] is:
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Проверка линковки криптографических библиотек.

<a id='build-4'></a>
## Сборка 4

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Проверка линковки криптографических библиотек.
- **Ошибки / Errors:** INFO - lld-link: error: undefined symbol: GetAuthenticodeHashAlgorithm ; INFO - lld-link: error: undefined symbol: FreeTrustAnchorX509Cache ; INFO - lld-link: error: undefined symbol: GetTrustAnchorX509FromAuthData ; INFO - lld-link: error: undefined symbol: AuthenticodeVerifyEx
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-23; 0:02:10; INFO - lld-link: error: undefined symbol: GetAuthenticodeHashAlgorithm ; INFO - lld-link: error: undefined symbol: FreeTrustAnchorX509Cache ; INFO - lld-link: error: undefined symbol: GetTrustAnchorX509FromAuthData ; INFO - lld-link: error: undefined symbol: AuthenticodeVerifyEx
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Повторная сборка базового UEFI после ошибок линковки.

<a id='build-5'></a>
## Сборка 5

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Повторная сборка базового UEFI после ошибок линковки.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:03:02
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Отдельная диагностическая прошивка UEFI.

<a id='build-6'></a>
## Сборка 6

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Отдельная диагностическая прошивка UEFI.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:03:28
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Диагностика входа в BDS и отображения статуса.

<a id='build-7'></a>
## Сборка 7

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Диагностика входа в BDS и отображения статуса.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:19
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Сводная диагностическая информация и проверка карты памяти.

<a id='build-8'></a>
## Сборка 8

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Сводная диагностическая информация и проверка карты памяти.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:16
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Явный возврат в Recovery кнопкой.

<a id='build-9'></a>
## Сборка 9

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Явный возврат в Recovery кнопкой.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:22
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Эксперимент с сохранением диагностического журнала pmsg.

<a id='build-10'></a>
## Сборка 10

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Эксперимент с сохранением диагностического журнала pmsg.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:40
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Одноразовый запуск диагностического журнала.

<a id='build-11'></a>
## Сборка 11

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Одноразовый запуск диагностического журнала.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:17
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Отдельный режим логирования без запуска ОС.

<a id='build-12'></a>
## Сборка 12

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Отдельный режим логирования без запуска ОС.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:15
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Контракт и проверки USB-транспорта.

<a id='build-13'></a>
## Сборка 13

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Контракт и проверки USB-транспорта.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:13
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Первая сборка подтверждения USB-отчёта (ACK).

<a id='build-14'></a>
## Сборка 14

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Первая сборка подтверждения USB-отчёта (ACK).
- **Ошибки / Errors:** INFO - UsbfnDwc3Dxe.c:297:16: error: pointer type mismatch ('DWC3_DEV *' and 'CHAR16 *' (aka 'unsigned short *')) [-Werror,-Wpointer-type-mismatch] ; ERROR - Compiler #error from UsbfnDwc3Dxe.c pointer type mismatch ('DWC3_DEV *' and 'CHAR16 *' (aka 'unsigned short *')) [-Werror,-Wpointer-type-mismatch] ; ERROR - Compiler #7000 from : Failed to execute command
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-23; 0:00:18; INFO - UsbfnDwc3Dxe.c:297:16: error: pointer type mismatch ('DWC3_DEV *' and 'CHAR16 *' (aka 'unsigned short *')) [-Werror,-Wpointer-type-mismatch] ; ERROR - Compiler #error from UsbfnDwc3Dxe.c pointer type mismatch ('DWC3_DEV *' and 'CHAR16 *' (aka 'unsigned short *')) [-Werror,-Wpointer-type-mismatch] ; ERROR - Compiler #7000 from : Failed to execute command
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Повторная сборка USB ACK после ошибки типов.

<a id='build-15'></a>
## Сборка 15

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Повторная сборка USB ACK после ошибки типов.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:38
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Проверка USB на уровне платы.

<a id='build-16'></a>
## Сборка 16

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Проверка USB на уровне платы.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:16
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG08: USB-диагностика.

<a id='build-17'></a>
## Сборка 17 / DIAG8

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG08: USB-диагностика.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:15; DIAG8
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG08: уточнение USB-пути.

<a id='build-18'></a>
## Сборка 18 / DIAG8

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG08: уточнение USB-пути.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:14; DIAG8
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG08: финальный компиляционный вариант USB-диагностики.

<a id='build-19'></a>
## Сборка 19 / DIAG8

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG08: финальный компиляционный вариант USB-диагностики.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-23; 0:00:11; DIAG8
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG09: читаемый крупный текст отчёта.

<a id='build-20'></a>
## Сборка 20 / DIAG9

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG09: читаемый крупный текст отчёта.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG9
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG09: итоговый компиляционный вариант интерфейса отчёта.

<a id='build-21'></a>
## Сборка 21 / DIAG9

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG09: итоговый компиляционный вариант интерфейса отчёта.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:14; DIAG9
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG10: диагностика подключения USB.

<a id='build-22'></a>
## Сборка 22 / DIAG10

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG10: диагностика подключения USB.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG10
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG10: финальная сборка USB-подключения.

<a id='build-23'></a>
## Сборка 23 / DIAG10

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG10: финальная сборка USB-подключения.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:12; DIAG10
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG11: условия допуска чтения зарядного контроллера.

<a id='build-24'></a>
## Сборка 24 / DIAG11

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG11: условия допуска чтения зарядного контроллера.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:16; DIAG11
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG12: проверка MUIC и USB-маршрута.

<a id='build-25'></a>
## Сборка 25 / DIAG12

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG12: проверка MUIC и USB-маршрута.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:17; DIAG12
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG13: проверка карты RAM и выделения памяти.

<a id='build-26'></a>
## Сборка 26 / DIAG13

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG13: проверка карты RAM и выделения памяти.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:20; DIAG13
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG14: пробный путь WinPE в оперативной памяти.

<a id='build-27'></a>
## Сборка 27 / DIAG14

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG14: пробный путь WinPE в оперативной памяти.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:16; DIAG14
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG14: повторная сборка пути WinPE RAM.

<a id='build-28'></a>
## Сборка 28 / DIAG14

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG14: повторная сборка пути WinPE RAM.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG14
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG15: FAT и Unicode-имена файлов.

<a id='build-29'></a>
## Сборка 29 / DIAG15

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG15: FAT и Unicode-имена файлов.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:22; DIAG15
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG16: штатный вход в BDS/native boot.

<a id='build-30'></a>
## Сборка 30 / DIAG16

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG16: штатный вход в BDS/native boot.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:23; DIAG16
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG16: USB-отчёт о состоянии UFS.

<a id='build-31'></a>
## Сборка 31 / DIAG16

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG16: USB-отчёт о состоянии UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:20; DIAG16
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG17: GPT и поиск ESP.

<a id='build-32'></a>
## Сборка 32 / DIAG17

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG17: GPT и поиск ESP.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG17
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG18: трассировка доступа к ESP.

<a id='build-33'></a>
## Сборка 33 / DIAG18

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG18: трассировка доступа к ESP.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:22; DIAG18
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG19: поиск SFS перед дальнейшей загрузкой.

<a id='build-34'></a>
## Сборка 34 / DIAG19

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG19: поиск SFS перед дальнейшей загрузкой.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:19; DIAG19
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG20: отметки ExitBootServices.

<a id='build-35'></a>
## Сборка 35 / DIAG20

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG20: отметки ExitBootServices.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG20
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG21: обычный переход управления загрузчику.

<a id='build-36'></a>
## Сборка 36 / DIAG21

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG21: обычный переход управления загрузчику.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:16; DIAG21
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG22: отметки EBS и меню клавиш.

<a id='build-37'></a>
## Сборка 37 / DIAG22

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG22: отметки EBS и меню клавиш.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG22
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG23: отдельная диагностика внешнего питаемого дока.

<a id='build-38'></a>
## Сборка 38 / DIAG23

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG23: отдельная диагностика внешнего питаемого дока.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:19; DIAG23
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG24: обычный путь Windows 11.

<a id='build-39'></a>
## Сборка 39 / DIAG24

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG24: обычный путь Windows 11.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG24
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG24: выбор обычной перезагрузки/Recovery.

<a id='build-40'></a>
## Сборка 40 / DIAG24

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG24: выбор обычной перезагрузки/Recovery.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:17; DIAG24
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG25: карта памяти и проверка UFS.

<a id='build-41'></a>
## Сборка 41 / DIAG25

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG25: карта памяти и проверка UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:17; DIAG25
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG26: вариант проверки Windows 11 без экспериментального компонента KEP.

<a id='build-42'></a>
## Сборка 42 / DIAG26

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG26: вариант проверки Windows 11 без экспериментального компонента KEP.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:20; DIAG26
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG27: проверка стандартной гранулярности 64 КБ.

<a id='build-43'></a>
## Сборка 43 / DIAG27

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG27: проверка стандартной гранулярности 64 КБ.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:03:11; DIAG27
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG28: отчёт по SuperSpeed и UFS.

<a id='build-44'></a>
## Сборка 44 / DIAG28

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG28: отчёт по SuperSpeed и UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:20; DIAG28
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG29: ручной выбор диагностик, USB SuperSpeed и UFS.

<a id='build-45'></a>
## Сборка 45 / DIAG29

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG29: ручной выбор диагностик, USB SuperSpeed и UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG29
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG30: русское меню/трассировка, первая компиляция.

<a id='build-46'></a>
## Сборка 46 / DIAG30

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG30: русское меню/трассировка, первая компиляция.
- **Ошибки / Errors:** INFO - WinpeTraceProtocol.h:8:36: error: unknown type name 'gt_snapshot' ; INFO - WinpeStage.c:83:8: error: unknown type name 'gt_snapshot' ; INFO - WinpeStage.c:110:222: error: use of undeclared identifier 'GT_MAP' ; INFO - WinpeStage.c:110:244: error: use of undeclared identifier 'GT_EBS_IN'
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-24; 0:00:13; DIAG30; INFO - WinpeTraceProtocol.h:8:36: error: unknown type name 'gt_snapshot' ; INFO - WinpeStage.c:83:8: error: unknown type name 'gt_snapshot' ; INFO - WinpeStage.c:110:222: error: use of undeclared identifier 'GT_MAP' ; INFO - WinpeStage.c:110:244: error: use of undeclared identifier 'GT_EBS_IN'
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG30: повторная компиляция русской диагностики и Recovery.

<a id='build-47'></a>
## Сборка 47 / DIAG30

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG30: повторная компиляция русской диагностики и Recovery.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG30
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG31: активный путь UFS.

<a id='build-48'></a>
## Сборка 48 / DIAG31

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG31: активный путь UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:26; DIAG31
- **Офлайн-кандидаты:** 2.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG31: уточнённые отметки допуска/остановки UFS.

<a id='build-49'></a>
## Сборка 49 / DIAG31

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Проверена семья DIAG; точный вариант не установлен.
- **Изменения / Changes:** DIAG31: уточнённые отметки допуска/остановки UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:24; DIAG31
- **Офлайн-кандидаты:** 2.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** DIAG31: пользователь сообщил UFS hold unproven и Recovery blocked. Активное чтение не подтверждено; конкретный вариант компиляции не установлен.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG32: наблюдение фактической остановки старого UFS.

<a id='build-50'></a>
## Сборка 50 / DIAG32

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Сообщён результат; точный артефакт не сопоставлен.
- **Изменения / Changes:** DIAG32: наблюдение фактической остановки старого UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG32
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** DIAG32: остановка старого контроллера и этапы FMP/SMU прошли; чтение не подтверждено, сбой инициализации линии связи.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG33: уточнённая инициализация контроллера UFS.

<a id='build-51'></a>
## Сборка 51 / DIAG33

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Сообщён результат; точный артефакт не сопоставлен.
- **Изменения / Changes:** DIAG33: уточнённая инициализация контроллера UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:17; DIAG33
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** DIAG33: запуск контроллера продвинулся до этапа 3, ошибка UIC/DME Link Startup; секторы ещё не прочитаны.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG34: уточнённый запуск линии связи UFS.

<a id='build-52'></a>
## Сборка 52 / DIAG34

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG34: уточнённый запуск линии связи UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:19; DIAG34
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG34: идентификатор сеанса отчёта.

<a id='build-53'></a>
## Сборка 53 / DIAG34

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Проверена семья DIAG; точный вариант не установлен.
- **Изменения / Changes:** DIAG34: идентификатор сеанса отчёта.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:13; DIAG34
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** DIAG34: новая трассировка подтвердила ошибку запуска связи UIC; возврат в TWRP подтверждён. Точный вариант компиляции отчёта не установлен.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG35: уточнённый сброс и снимок состояния UFS.

<a id='build-54'></a>
## Сборка 54 / DIAG35

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Проверена семья DIAG; точный вариант не установлен.
- **Изменения / Changes:** DIAG35: уточнённый сброс и снимок состояния UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:18; DIAG35
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный DIAG35-R1 у пользователя упал до меню UEFI с ASSERT CPU Exception Handler. Это не доказательство результата исходной DIAG35 из данного лога.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG36: отдельная проверка сброса линии связи.

<a id='build-55'></a>
## Сборка 55 / DIAG36

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG36: отдельная проверка сброса линии связи.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:04:30; DIAG36
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG37: контроль повторной инициализации HBA.

<a id='build-56'></a>
## Сборка 56 / DIAG37

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG37: контроль повторной инициализации HBA.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:30; DIAG37
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG38: проверка IRQ по исходникам Linux.

<a id='build-57'></a>
## Сборка 57 / DIAG38

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG38: проверка IRQ по исходникам Linux.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:05:01; DIAG38
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG38: уточнённый последовательный диагностический вывод.

<a id='build-58'></a>
## Сборка 58 / DIAG38

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG38: уточнённый последовательный диагностический вывод.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG38
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG39: транспорт UFS и обработка остановки запроса.

<a id='build-59'></a>
## Сборка 59 / DIAG39

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG39: транспорт UFS и обработка остановки запроса.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:19; DIAG39
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG40: уточнение структуры команд устройства UFS.

<a id='build-60'></a>
## Сборка 60 / DIAG40

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG40: уточнение структуры команд устройства UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:25; DIAG40
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG41: стандартная работа DMA UFS.

<a id='build-61'></a>
## Сборка 61 / DIAG41

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG41: стандартная работа DMA UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:26; DIAG41
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG42: проверка привязки запросов UFS.

<a id='build-62'></a>
## Сборка 62 / DIAG42

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG42: проверка привязки запросов UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:31; DIAG42
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG43: инициализация накопителя.

<a id='build-63'></a>
## Сборка 63 / DIAG43

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG43: инициализация накопителя.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:28; DIAG43
- **Офлайн-кандидаты:** 1.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG44–52: несколько последовательных сборок UFS, WinPE и EBS; см. вложенные прогоны.

<a id='build-64'></a>
## Сборка 64 / DIAG44–52

- **Компиляция / Compile:** Смешанный результат нескольких прогонов. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG44–52: несколько последовательных сборок UFS, WinPE и EBS; см. вложенные прогоны.
- **Ошибки / Errors:** INFO - G973fUfsNative.c:95:7: error: call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; INFO - G973fUfsNative.c:95:6: error: incompatible integer to pointer conversion assigning to 'void *' from 'int' [-Wint-conversion] ; INFO - G973fUfsNative.c:108:10: error: call to undeclared function 'Sha256Free'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from G973fUfsNative.c call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; INFO - ResetSystem.c:25:19: error: call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from ResetSystem.c call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #7000 from : Failed to execute command
- **Прогоны компиляции / Compile runs:** 12.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG44
  - Скомпилировано; 2026-12-24; 0:00:22; DIAG44
  - Скомпилировано; 2026-12-24; 0:00:31; DIAG45
  - Ошибка компиляции; 2026-12-24; 0:00:12; DIAG46; INFO - G973fUfsNative.c:95:7: error: call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; INFO - G973fUfsNative.c:95:6: error: incompatible integer to pointer conversion assigning to 'void *' from 'int' [-Wint-conversion] ; INFO - G973fUfsNative.c:108:10: error: call to undeclared function 'Sha256Free'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from G973fUfsNative.c call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration]
  - Скомпилировано; 2026-12-24; 0:00:28; DIAG46
  - Скомпилировано; 2026-12-24; 0:00:25; DIAG47
  - Ошибка компиляции; 2026-12-24; 0:00:16; DIAG48; INFO - ResetSystem.c:25:19: error: call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from ResetSystem.c call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #7000 from : Failed to execute command
  - Скомпилировано; 2026-12-24; 0:00:29; DIAG48
  - Скомпилировано; 2026-12-24; 0:00:29; DIAG49
  - Скомпилировано; 2026-12-24; 0:00:28; DIAG50
  - Скомпилировано; 2026-12-24; 0:00:37; DIAG51
  - Скомпилировано; 2026-12-24; 0:00:26; DIAG52
- **Офлайн-кандидаты:** 9.
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
  - offline byte validation passed, unsigned, hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Вложенные прогоны (пронумерованы внутри этой записи):**
  - 1. DIAG44 — Скомпилировано; 2026-12-24; 0:00:21. DIAG44: проверка готовности SCSI/UFS. Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 2. DIAG44 — Скомпилировано; 2026-12-24; 0:00:22. DIAG44: финальная компиляционная проверка готовности накопителя. Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 3. DIAG45 — Скомпилировано; 2026-12-24; 0:00:31. DIAG45: штатный диагностический журнал. Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 4. DIAG46 — Ошибка компиляции; 2026-12-24; 0:00:12. DIAG46: проверка хеша WinPE (первая компиляция). Ошибки: INFO - G973fUfsNative.c:95:7: error: call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; INFO - G973fUfsNative.c:95:6: error: incompatible integer to pointer conversion assigning to 'void *' from 'int' [-Wint-conversion] ; INFO - G973fUfsNative.c:108:10: error: call to undeclared function 'Sha256Free'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from G973fUfsNative.c call to undeclared function 'Sha256New'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 5. DIAG46 — Скомпилировано; 2026-12-24; 0:00:28. DIAG46: повторная компиляция проверки целостности WinPE. Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 6. DIAG47 — Скомпилировано; 2026-12-24; 0:00:25. DIAG47: штатный путь WinPE через UFS. Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 7. DIAG48 — Ошибка компиляции; 2026-12-24; 0:00:16. DIAG48: первая компиляция удержания статуса ошибки. Ошибки: INFO - ResetSystem.c:25:19: error: call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #error from ResetSystem.c call to undeclared function 'UINT64_C'; ISO C99 and later do not support implicit function declarations [-Wimplicit-function-declaration] ; ERROR - Compiler #7000 from : Failed to execute command Отдельный аппаратный результат не записан. Следующий сохранённый прогон DIAG в этой группе.
  - 8. DIAG48 — Скомпилировано; 2026-12-24; 0:00:29. DIAG48: финальная компиляция диагностики перехода. Телефон: Сообщён результат; точный артефакт не сопоставлен. LoadImage и подготовка запуска прошли; образ прочитан примерно за 17 с, ошибка возникла при начале загрузки Windows. Контроль ядра не подтверждён. Следующий сохранённый прогон DIAG в этой группе.
  - 9. DIAG49 — Скомпилировано; 2026-12-24; 0:00:29. DIAG49: отдельные отметки обработчиков ExitBootServices. Телефон: Сообщён результат; точный артефакт не сопоставлен. Видео: все 10 обработчиков C01–C10 завершились; сбой после них. Следующий сохранённый прогон DIAG в этой группе.
  - 10. DIAG50 — Скомпилировано; 2026-12-24; 0:00:28. DIAG50: финальные отметки EBS. Телефон: Сообщён результат; точный артефакт не сопоставлен. Видео: все 8 финальных операций, EBS7 виден; Windows не запустилась. Следующий сохранённый прогон DIAG в этой группе.
  - 11. DIAG51 — Скомпилировано; 2026-12-24; 0:00:37. DIAG51: прямой физический ESP. Телефон: Сообщён результат; точный артефакт не сопоставлен. Оба отчёта: EFI_ALREADY_STARTED до запуска Windows, повторная регистрация ESP. Следующий сохранённый прогон DIAG в этой группе.
  - 12. DIAG52 — Скомпилировано; 2026-12-24; 0:00:26. DIAG52: подписанный загрузчик из физического ESP. Телефон: Сообщён результат; точный артефакт не сопоставлен. Физический ESP прочитал около 309 МБ, 78 записей отчёта, EBS7; Windows сбросилась после перехода. Режим RAM-диска исключён. Следующий сохранённый прогон DIAG в этой группе.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: офлайн-проверка журналирования.

<a id='build-65'></a>
## Сборка 65 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: офлайн-проверка журналирования.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:04:28; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: компиляционная проверка xHCI.

<a id='build-66'></a>
## Сборка 66 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: компиляционная проверка xHCI.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:26; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: проверка описания памяти, принадлежащей платформе.

<a id='build-67'></a>
## Сборка 67 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: проверка описания памяти, принадлежащей платформе.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:57; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: компиляционная проверка свежести наблюдений USB.

<a id='build-68'></a>
## Сборка 68 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: компиляционная проверка свежести наблюдений USB.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:23; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: интеграционная проверка ACPI и пассивных сведений о таче.

<a id='build-69'></a>
## Сборка 69 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: интеграционная проверка ACPI и пассивных сведений о таче.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:33; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: пассивные проверки питания и скорости.

<a id='build-70'></a>
## Сборка 70 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: пассивные проверки питания и скорости.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:34; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: проверка загрузочного отображения.

<a id='build-71'></a>
## Сборка 71 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: проверка загрузочного отображения.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:28; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: пассивные сведения о камерах.

<a id='build-72'></a>
## Сборка 72 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: пассивные сведения о камерах.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:32; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: пассивная проверка дисплея/GPU.

<a id='build-73'></a>
## Сборка 73 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: пассивная проверка дисплея/GPU.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:29; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: компиляционная проверка non-discoverable устройств.

<a id='build-74'></a>
## Сборка 74 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: компиляционная проверка non-discoverable устройств.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:21; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: линковка USB host-кода платы, без аппаратного подтверждения.

<a id='build-75'></a>
## Сборка 75 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: линковка USB host-кода платы, без аппаратного подтверждения.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:25; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: компиляционная проверка остановки USB host.

<a id='build-76'></a>
## Сборка 76 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: компиляционная проверка остановки USB host.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:32; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: офлайн-проверка FV профиля USB host.

<a id='build-77'></a>
## Сборка 77 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: офлайн-проверка FV профиля USB host.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:24; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: ёмкость трассировки ACPM.

<a id='build-78'></a>
## Сборка 78 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: ёмкость трассировки ACPM.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:32; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: область позднего журнала pstore.

<a id='build-79'></a>
## Сборка 79 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: область позднего журнала pstore.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:23; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: пассивные данные о CPU и передаче управления.

<a id='build-80'></a>
## Сборка 80 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: пассивные данные о CPU и передаче управления.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:25; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: runtime, ввод и перезагрузка.

<a id='build-81'></a>
## Сборка 81 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: runtime, ввод и перезагрузка.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:16; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: звуковой интерфейс с проверкой готовности владельца.

<a id='build-82'></a>
## Сборка 82 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: звуковой интерфейс с проверкой готовности владельца.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:34; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: штатные ограничения runtime debug/framebuffer.

<a id='build-83'></a>
## Сборка 83 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: штатные ограничения runtime debug/framebuffer.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:51; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: первая компиляционная проверка виртуальных часов.

<a id='build-84'></a>
## Сборка 84 / DIAG53

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: первая компиляционная проверка виртуальных часов.
- **Ошибки / Errors:** INFO - G973fVirtualRealTimeClockLib.c:6:10: fatal error: 'Library/RealTimeClockLib.h' file not found ; ERROR - G973fVirtualRealTimeClockLib.c:6:10: fatal error: 'Library/RealTimeClockLib.h' file not found ; ERROR - Compiler #7000 from : Failed to execute command
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-24; 0:00:11; DIAG53; INFO - G973fVirtualRealTimeClockLib.c:6:10: fatal error: 'Library/RealTimeClockLib.h' file not found ; ERROR - G973fVirtualRealTimeClockLib.c:6:10: fatal error: 'Library/RealTimeClockLib.h' file not found ; ERROR - Compiler #7000 from : Failed to execute command
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: отдельная компиляция компонента RTC.

<a id='build-85'></a>
## Сборка 85 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: отдельная компиляция компонента RTC.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:49; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: условия допуска обычной runtime-перезагрузки.

<a id='build-86'></a>
## Сборка 86 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: условия допуска обычной runtime-перезагрузки.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:19; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: наблюдение перед освобождением UFS.

<a id='build-87'></a>
## Сборка 87 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: наблюдение перед освобождением UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:25; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: первая компиляция привязки pstore к сеансу.

<a id='build-88'></a>
## Сборка 88 / DIAG53

- **Компиляция / Compile:** Ошибка компиляции / Compile failure. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: первая компиляция привязки pstore к сеансу.
- **Ошибки / Errors:** INFO - WinpeTraceProtocol.h:8:36: error: unknown type name 'gt_snapshot' ; ERROR - Compiler #error from WinpeTraceProtocol.h unknown type name 'gt_snapshot' ; ERROR - Compiler #7000 from : Failed to execute command
- **Прогоны компиляции / Compile runs:** 1.
  - Ошибка компиляции; 2026-12-24; 0:00:13; DIAG53; INFO - WinpeTraceProtocol.h:8:36: error: unknown type name 'gt_snapshot' ; ERROR - Compiler #error from WinpeTraceProtocol.h unknown type name 'gt_snapshot' ; ERROR - Compiler #7000 from : Failed to execute command
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: повторная компиляция проверки идентичности сеанса pstore.

<a id='build-89'></a>
## Сборка 89 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: повторная компиляция проверки идентичности сеанса pstore.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:22; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: DIAG53: интеграционная проверка сенсорного меню.

<a id='build-90'></a>
## Сборка 90 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** DIAG53: интеграционная проверка сенсорного меню.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:27; DIAG53
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: ACPM: отдельная проверка линковки провайдера.

<a id='build-91'></a>
## Сборка 91 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** ACPM: отдельная проверка линковки провайдера.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:12
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: ACPM: интеграционная проверка FV.

<a id='build-92'></a>
## Сборка 92 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** ACPM: интеграционная проверка FV.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-24; 0:00:15
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: ACPM: диагностическая проверка карты ресурсов.

<a id='build-93'></a>
## Сборка 93 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** ACPM: диагностическая проверка карты ресурсов.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:43
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: ACPM: только проверка карты, без новых аппаратных операций.

<a id='build-94'></a>
## Сборка 94 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Сообщён результат; точный артефакт не сопоставлен.
- **Изменения / Changes:** ACPM: только проверка карты, без новых аппаратных операций.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:16
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** На DIAG94 пользователь сообщил, что требовались несколько нажатий Volume Down и увидел Recovery: booting. Автоматический переход этим наблюдением не подтверждён.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Совместная сборка Recovery, сенсора и xHCI.

<a id='build-95'></a>
## Сборка 95 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Совместная сборка Recovery, сенсора и xHCI.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:22
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Совместная сборка аудиодиагностики.

<a id='build-96'></a>
## Сборка 96 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Совместная сборка аудиодиагностики.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:26
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Проверка остановки DWC3.

<a id='build-97'></a>
## Сборка 97 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Проверка остановки DWC3.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:17
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Проверка завершения DWC3 и карты аудио.

<a id='build-98'></a>
## Сборка 98 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Проверка завершения DWC3 и карты аудио.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:41
- **Офлайн-кандидат / Offline candidate:** отдельная запись манифеста отсутствует. / No separate manifest record.
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Стандартная ACPI PPTT для реально работающего BSP, проверка тайминга сенсора.

<a id='build-99'></a>
## Сборка 99 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** Стандартная ACPI PPTT для реально работающего BSP, проверка тайминга сенсора.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:02:46
- **Офлайн-кандидаты:** 1.
  - DIAG53 build99 ordinary ACPI PPTT and touch timing candidate; hardware ACPM and WinPE not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический ACPI=SUCCESS, отчёты получены; переход в TWRP по Recovery подтверждён, ADB доступен. Windows не запускалась.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Штатный путь подписанного WinPE через существующий ESP и PPTT.

<a id='build-100'></a>
## Сборка 100 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Штатный путь подписанного WinPE через существующий ESP и PPTT.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:18
- **Офлайн-кандидаты:** 1.
  - DIAG53 build100 normal stock WinPE entry and ACPI PPTT; Windows hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Ограниченный кэш UFS и телеметрия заряда, штатный WinPE.

<a id='build-101'></a>
## Сборка 101 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** Ограниченный кэш UFS и телеметрия заряда, штатный WinPE.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:19
- **Офлайн-кандидаты:** 1.
  - DIAG53 build101 guarded read cache and SOC telemetry, normal WinPE; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический отчёт CRC, прочитано около 308 МБ с ESP; последняя экранная отметка EBS7. Фактический запуск Windows не подтверждён.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Обработка ошибок GOP и стандартные пакетные операции UFS.

<a id='build-102'></a>
## Сборка 102 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Сообщён результат; точный артефакт не сопоставлен.
- **Изменения / Changes:** Обработка ошибок GOP и стандартные пакетные операции UFS.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:21
- **Офлайн-кандидаты:** 1.
  - DIAG53 build102 GOP error handling and standard bulk UFS memory operations, normal WinPE; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Подтверждена нативная работа чтения UFS в эксперименте #102; запуск Windows не доказан.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: UEFI-first меню, инвентаризация служб, состояния питания и OTG.

<a id='build-103'></a>
## Сборка 103 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** UEFI-first меню, инвентаризация служб, состояния питания и OTG.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:25
- **Офлайн-кандидаты:** 1.
  - DIAG53 build103 UEFI-only menu, service/rail/OTG observations and charge metrics; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физические проверки ACPI/RAM/GOP PASS. Остальные перечисленные функции не следует считать готовыми только по сборке.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Повторяемое пассивное наблюдение OTG и подробности USB-отказа.

<a id='build-104'></a>
## Сборка 104 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Повторяемое пассивное наблюдение OTG и подробности USB-отказа.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:15
- **Офлайн-кандидаты:** 1.
  - DIAG53 build104 UEFI-only menu, repeatable non-owning OTG observation and USB fault detail; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Наблюдения OTG через существующий владелец USBFN, жизненный цикл клавиш.

<a id='build-105'></a>
## Сборка 105 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Отдельного подтверждённого теста этой сборки нет. / No separate confirmed test of this build.
- **Изменения / Changes:** Наблюдения OTG через существующий владелец USBFN, жизненный цикл клавиш.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:22
- **Офлайн-кандидаты:** 1.
  - DIAG53 build105 UEFI-only menu, OTG observations via existing USBFN owner, input notification lifecycle; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Отдельный подтверждённый результат работы на телефоне для этой сборки в доступных материалах не найден. / No separate confirmed on-device result for this build was found.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: История USB-ролей, 12 дополнительных групп стандартных служб, проверка аргументов GOP.

<a id='build-106'></a>
## Сборка 106 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** История USB-ролей, 12 дополнительных групп стандартных служб, проверка аргументов GOP.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:25
- **Офлайн-кандидаты:** 1.
  - DIAG53 build106 UEFI-only menu, role observation history, 12 additional standard service inventories, GOP argument fix; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический отчёт 138/138, обнаружены 5 из 12 дополнительных групп служб. После возврата TWRP pstore пуст; сохранение журнала после сброса не подтверждено.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Резервный диагностический экран: две попытки USB, история роли и сводка служб.

<a id='build-107'></a>
## Сборка 107 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Сообщён результат; точный артефакт не сопоставлен.
- **Изменения / Changes:** Резервный диагностический экран: две попытки USB, история роли и сводка служб.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:19
- **Офлайн-кандидаты:** 1.
  - DIAG53 build107 UEFI-only screen fallback, USB attempt statuses, role history and services summary; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** TWRP после #107 подтверждён подключённым; отдельного результата всех функций в доступной сводке нет.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Тач: FIFO 32 событий; логический ESP BlockIO/DiskIo/FAT, только чтение и подтверждение завершения.

<a id='build-108'></a>
## Сборка 108 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** Тач: FIFO 32 событий; логический ESP BlockIO/DiskIo/FAT, только чтение и подтверждение завершения.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:27
- **Офлайн-кандидаты:** 1.
  - DIAG53 build108 UEFI-only menu, touch FIFO32, read-only ESP BlockIO DiskIo FAT file probe and close-only lifecycle; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический отчёт 155/155: logical ESP и DiskIo success, повторный FAT connect EFI_NOT_FOUND, FILES=0, CLEAN=1; 61 блок прочитан, корректное завершение.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Штатное обнаружение уже подключённого FAT/SFS; проверка настоящего владельца и четырёх EFI-файлов.

<a id='build-109'></a>
## Сборка 109 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** Штатное обнаружение уже подключённого FAT/SFS; проверка настоящего владельца и четырёх EFI-файлов.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 1.
  - Скомпилировано; 2026-12-25; 0:00:19
- **Офлайн-кандидаты:** 1.
  - DIAG53 build109 UEFI-only, standard FAT driver binding discovery and read-only ESP probe; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический отчёт 164/164; штатный FAT/SFS прочитал все четыре файла (4/4), CLEAN=1. Внешняя запись не выполнялась. Windows не стартовала.
- **Следующий этап по журналу / Recorded next step:** Следующий записанный этап: Проверка подписанного EFI-загрузчика полноценной Windows: штатный LoadImage/путь/UnloadImage; без исполнения.

<a id='build-110'></a>
## Сборка 110 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** Проверка подписанного EFI-загрузчика полноценной Windows: штатный LoadImage/путь/UnloadImage; без исполнения.
- **Ошибки компиляции в основной записи:** не записаны.
- **Прогоны компиляции / Compile runs:** 2.
  - Скомпилировано; 2026-12-25; 0:00:18
  - Скомпилировано; 2026-12-25; 0:00:18
- **Офлайн-кандидаты:** 1.
  - DIAG53 build110 full Windows signed-loader admission without execution, touch sensing lifecycle; hardware boot not proven; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** Физический отчёт 170/170: подлинный Windows Boot Manager принят штатным LoadImage, точный путь и UnloadImage успешны. StartImage не выполнялся. Windows не запущена.
- **Следующий этап по журналу / Recorded next step:** Подготовить обычный установленный Windows 11 ARM64 на отдельном разделе, проверить BCD/NTFS и совместимый подписанный нативный UFS-драйвер; фактический запуск ещё не подтверждён.

<a id='build-111'></a>
## Сборка 111 / DIAG53

- **Компиляция / Compile:** Скомпилировано. **Телефон / Device:** Аппаратный результат подтверждён отчётом.
- **Изменения / Changes:** После переноса 100 ГБ и установки 107 файлов EFI/BCD добавлен стандартный read-only BlockIO раздела Windows и проверка канонического BootMgr. Добавлены напряжение и средний ток АКБ; исправлена обработка ошибок ACPM. Уникальная метка [метка сборки]. Secure Boot сохранён, StartImage не выполняется.
- **Ошибки / Errors:** Первый офлайн-образ имел старую метку отчёта; исправлено до прошивки.
- **Прогоны компиляции / Compile runs:** 2.
  - Скомпилировано; 2026-12-25; 0:00:21
  - Скомпилировано; 2026-12-25; 0:00:24
- **Офлайн-кандидаты:** 1.
  - Финальный BOOT: 67 EFI / 57 FFS; SHA совпал после записи; 57671680 Б; контрольная сумма записана в локальном манифесте
- **Аппаратный результат / Hardware result:** №111 [метка сборки]: REPORT CRC, все 164/164 TRACE CRC/commit. Tag47 BCD/BootMgr/BlockIO #39 BPB/retire все SUCCESS; tag45 LoadImage/LoadedImage/UnloadImage все SUCCESS; tag44 cleanup 0xB CLEAN1. Windows не запускалась.
- **Следующий этап по журналу / Recorded next step:** Реализовать штатную передачу UFS в Windows и подписанный драйвер; затем запуск полной Windows.



## Windows media — 25.12.2026 (отдельно от 111 сборок UEFI)

- 13:44 МСК: завершена сборка пользовательского UUP ISO 23H2, 8 724 207 616 Б; выбран индекс 2 Windows 11 Pro ARM64 22631.2861 ru-RU, подтверждены Microsoft-подписи загрузочных EFI файлов.
- 17:44 МСК: отдельный NTFS 4Kn образ развёрнут обычным WIM apply (RC0), логический размер 99 999 547 392 Б, фактически выделено 13 668 110 336 Б. Проверены ключевые файлы, образ 26300 сохранён. Полный повторный SHA образа не выполнялся. Не установлен на телефон, не пройден запуск ядра.
- Загрузка 23H2 и совместимость штатного UFS-драйвера исследуются отдельно; это не новая сборка UEFI и не результат аппаратного запуска.

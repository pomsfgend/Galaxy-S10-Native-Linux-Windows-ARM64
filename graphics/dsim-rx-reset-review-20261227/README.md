# DSIM native RX/ACK and reset review / Нативный DSIM RX/ACK и reset review

- [RX/ACK actual code and proof](rx/README.md)
- [Reset ownership candidate and exact aggregate clock analysis](reset/README.md)
- [Earlier native host transfer](../dsim-host-transfer-review-20261227)
- [Panel and PHY lifecycle](../s6e3ha9-native-link-lifecycle-review-20261227)

RU: Три выбранных ARM64 объекта скомпилированы под точное ядро v9, 20+18+8 fixture checks PASS. Реальный RX parser/transmit callback и normal reset-control API в исходниках, не зарегистрированные и не установленные. Новых аппаратных тестов, доступа к панели или смены режима нет. Не подменять aggregate clock листовыми clocks/APB; нужна полноценная подтверждённая native ownership цепочка.

EN: Three exact v9 selected ARM64 object compiles; 46 host fixture checks across RX parser/transaction, host routing and reset gate. Neither native provider nor host is registered or installed. No physical panel access, reset, device changes or mode admission. See source-specific proof and exact OEM links. GPL source attribution preserved, no binaries.

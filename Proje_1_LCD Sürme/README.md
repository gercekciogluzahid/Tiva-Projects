# 1. 16x2 LCD sürme

HD44780 uyumlu 16x2 LCD, 4-bit modda ve hazır LCD kütüphanesi kullanmadan sürülür.

- Açılışta birinci satırda ad, ikinci satırda öğrenci numarası ortalanmış görünür. 3 saniye sonra ekran temizlenir.
- `MIKROISLEMCI` yazısı ikinci satırda sağdan sola kayar.
- İmleç açma/kapama ve ekran kaydırma komutları birer kez gösterilir.

## Devre

![Devre şeması](docs/sema.svg)

| LCD | Tiva |
| --- | --- |
| RS | PB0 |
| E | PB1 |
| D4, D5, D6, D7 | PB4, PB5, PB6, PB7 |
| RW, VSS, K | GND |
| VDD | +5 V (VBUS) |
| V0 | 10 kΩ potansiyometrenin orta ucu |
| A | Direnç üzerinden +5 V |

## Kod

Her bayt iki parçada gönderilir. `LCD_Yarim` üst dört biti pinlere yazar ve E darbesi verir. `LCD_Komut` ve `LCD_Karakter` bu fonksiyonu iki kez çağırır. RW toprağa bağlı olduğu için meşgul bayrağı okunmaz, komutlardan sonra beklenir.

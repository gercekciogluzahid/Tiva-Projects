# 5. LM35 sıcaklık ve seri port

Dördüncü projeye LM35 sıcaklık sensörü eklenmiştir. Üst satırda saat ve sıcaklık, alt satırda bilgisayardan gelen yazı görünür.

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

| LM35 | Tiva |
| --- | --- |
| VOUT | PE3 (AIN0) |
| +VS | +5 V (VBUS) |
| GND | GND |

## Kod

- Timer0A kesmesi saniyeyi sayar. Her saniye sıcaklık okunur ve LCD yenilenir.
- LM35 derece başına 10 mV verir. ADC sonucu milivolta çevrildiğinde 1 mV, 0,1 °C'ye karşılık gelir.
- Sıcaklık her saniye `T:25.3` biçiminde seri porta da yazılır.

Bilgisayar tarafında [4. projedeki uygulama](../04-seri-port-saat/pc) kullanılır. Uygulama yazı ve saat gönderir, gelen sıcaklığı göstermez.

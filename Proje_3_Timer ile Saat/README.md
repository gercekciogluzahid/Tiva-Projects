# 3. Timer ile dijital saat

Saat bilgisi Timer0 ile üretilir ve LCD'nin ikinci satırında `SS:DD:SS` biçiminde gösterilir.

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

Timer0A 40 MHz sistem saatiyle saniyede bir kesme üretir. Kesme yalnızca gün içindeki saniyeyi artırır. LCD ana döngüde güncellenir ve sadece değişen haneler yeniden yazılır.

Başlangıç saati `main.c` içindeki `BASLANGIC_SAAT`, `BASLANGIC_DAKIKA` ve `BASLANGIC_SANIYE` ile ayarlanır.

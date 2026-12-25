# Tiva C LaunchPad projeleri

TM4C123GXL kartı (TM4C123GH6PM) ile hazırlanmış mikrodenetleyici projeleri. Her klasörde kaynak kod, devre şeması ve kısa bir açıklama bulunur.

| No | Proje | Kullanılan birimler |
| --- | --- | --- |
| 1 | [16x2 LCD sürme, 4-bit mod](01-lcd-surme) | GPIO |
| 2 | [Butonla LED süresi ayarı](02-buton-led) | GPIO, buton ark önleme |
| 3 | [Timer ile dijital saat](03-timer-saat) | Timer0, Kesme |
| 4 | [Seri porttan LCD ve saat ayarı](04-seri-port-saat) | UART0, SharpDevelop |
| 5 | [LM35 sıcaklık ve seri port](05-seri-port-lm35) | ADC0, UART0, Timer0, SharpDevelop |
| 6 | [RGB LED renk geçişi](06-rgb-led) | Register düzeyinde GPIO |

## Klasör yapısı

- `tiva`: Code Composer Studio projesi
- `pc`: SharpDevelop projesi (4. ve 5. projede)
- `docs`: devre şeması

## Derleme

1. Code Composer Studio ve TivaWare 2.2.0.295 kurulu olmalı. Projeler TivaWare'i `C:\ti\TivaWare_C_Series-2.2.0.295` klasöründe arar. Farklı bir yerdeyse include ve linker yollarını proje ayarlarından değiştir.
2. CCS'te **Import CCS Projects** ile ilgili `tiva` klasörünü seç.
3. Derle ve DEBUG USB portundan karta yükle.

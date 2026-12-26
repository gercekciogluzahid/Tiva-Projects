# Tiva C LaunchPad projeleri

TM4C123GXL kartı (TM4C123GH6PM) ile hazırlanmış mikrodenetleyici projeleri. Her klasörde kaynak kod, devre şeması ve kısa bir açıklama bulunur.

| No | Proje | Kullanılan birimler |
| --- | --- | --- |
| 1 | [16x2 LCD sürme, 4-bit mod](<Proje_1_LCD Sürme>) | GPIO |
| 2 | [Butonla LED süresi ayarı](<Proje_2_Buton_LED>) | GPIO, buton ark önleme |
| 3 | [Timer ile dijital saat](<Proje_3_Timer ile Saat>) | Timer0, Kesme |
| 4 | [Seri porttan LCD ve saat ayarı](<Proje_4_SeriPort Veri aktarımı>) | UART0, SharpDevelop |
| 5 | [LM35 sıcaklık ve seri port](<Proje_5_Seriport_LM35 dahil>) | ADC0, UART0, Timer0, SharpDevelop |
| 6 | [RGB LED renk geçişi](<Proje_6_RGB LED Sürme>) | Register düzeyinde GPIO |

## Klasör yapısı

- `tiva`: Code Composer Studio kaynak dosyaları
- `pc`: SharpDevelop projesi (4. ve 5. projede)
- `docs`: devre şeması

## Derleme

1. Code Composer Studio ve TivaWare 2.2.0.295 kurulu olmalı.
2. CCS'te TM4C123GH6PM için boş bir proje aç, ilgili `tiva` klasöründeki `.c` ve `.cmd` dosyalarını projeye kopyala.
3. Proje ayarlarında include yoluna TivaWare klasörünü, linker kütüphanelerine `driverlib/ccs/Debug/driverlib.lib` dosyasını ekle. 6. projede bu adım gerekmez.
4. Derle ve DEBUG USB portundan karta yükle.

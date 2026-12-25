# 4. Seri porttan LCD ve saat ayarı

Bilgisayardaki SharpDevelop uygulamasından gönderilen yazı LCD'nin alt satırında görünür. Üst satırda saat ilerler ve istendiğinde bilgisayardan ayarlanır.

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

Bilgisayar bağlantısı kartın DEBUG USB portundan yapılır. UART0 ayarı 9600 baud, 8 veri biti, eşliksiz, 1 dur bitidir.

## Paket biçimi

| Paket | Sonuç |
| --- | --- |
| `*Merhaba\n` | Alt satıra yazar, en fazla 16 karakter |
| `#12:23:06\n` | Saati 12:23:06 yapar |

## Çalıştırma

1. `tiva` klasöründeki projeyi CCS ile derleyip karta yükle.
2. `pc/SeriPortOdevi.sln` dosyasını SharpDevelop ile aç ve F5 ile çalıştır. Proje .NET Framework 4.0 hedefler.
3. Kartın COM portunu seçip **Bağlan** düğmesine bas.
4. Mesaj yazıp gönder ya da saati seçip **Saat gönder** düğmesine bas.

Uygulama Türkçe harfleri LCD'nin gösterebildiği karşılıklarına çevirir.

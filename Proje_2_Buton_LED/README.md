# 2. Butonla LED süresi ayarı

Kart üzerindeki kırmızı LED yanıp söner. Süre iki butonla değiştirilir.

| Eleman | Pin | Görevi |
| --- | --- | --- |
| Kırmızı LED | PF1 | Başlangıçta 500 ms yanık, 500 ms sönük |
| SW1 | PF4 | Süreyi 100 ms artırır, en fazla 2000 ms |
| SW2 | PF0 | Süreyi 100 ms azaltır, en az 100 ms |

## Devre

![Devre şeması](docs/sema.svg)

Bütün elemanlar kartın üzerindedir. LED devresi sadeleştirilerek gösterilmiştir.

## Kod

Ana döngü 10 ms'lik adımlarla ilerler ve her adımda butonları okur. Böylece LED yanık ya da sönükken yapılan basışlar kaçmaz. Bir durum 20 ms boyunca değişmezse geçerli sayılır. Basılı tutulan buton yalnızca bir adım üretir.

PF0 kilitli bir pin olduğu için kullanılmadan önce kilidi açılır.

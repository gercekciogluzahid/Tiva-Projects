# 6. RGB LED renk geçişi

Kart üzerindeki RGB LED sırayla beyaz, kırmızı, mor, mavi, turkuaz, yeşil ve sarı yanar.

| Renk | Pin |
| --- | --- |
| Kırmızı | PF1 |
| Mavi | PF2 |
| Yeşil | PF3 |

## Devre

![Devre şeması](docs/sema.svg)

Bütün elemanlar kartın üzerindedir. LED devresi sadeleştirilerek gösterilmiştir.

## Kod

Bu projede TivaWare fonksiyonları kullanılmaz, Port F registerlarına doğrudan adresleriyle erişilir. Ara renkler ilgili bitlerin birlikte 1 yapılmasıyla elde edilir.

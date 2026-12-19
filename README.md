# Ozan: Konsol RPG Oyunu

Bir ozanın köydeki ve maceralardaki hayatını anlatan, C ile yazılmış metin tabanlı bir rol yapma oyunu. Oyuncu ozana bir ad ve çalgı seçer, köy meydanından kamp alanına, şifahaneye, hana ya da maceraya gider. Her eylem açlık, hijyen, enerji ve yorgunluk gibi nitelikleri değiştirir; can sıfıra inerse oyun biter.

Algoritmalar ve Programlama dersi dönem projesi, Bursa Teknik Üniversitesi, 1. sınıf (2024-2025 Güz).

**Proje ekibi:** Enes Erkani · İsmail Emre Taşbilek

## Oyun

```
                        THE BARD

         Koy Meydani
 1-Kamp Alanina Git
 2-Sifahaneye Git
 3-Han'a Git
 4-Maceraya Atil
 5-Beceriler (Kalan Puan:5)
 6-Durum
 7-Oyunu Bitir
```

- **Nitelikler:** can, tokluk, hijyen, enerji, yorgunluk, mutluluk. Hepsi 0 ile 100 arasında tutulur, kritik seviyeye düşünce uyarı verilir.
- **Beceriler:** güç, dayanıklılık, çeviklik, karizma, avcılık. 3'ten başlar, seviye atladıkça kazanılan puanlarla artırılır.
- **Para:** Oyuncu 10 altınla başlar. Handa çalgı çalıp şarkı söyleyerek (kazanç karizma ve hijyene bağlı) ya da maceralarda yağma yaparak para kazanılır.
- **Maceralar:** yakın çevrede şifalı bitki toplama ve avlanma; kolay, orta ve zor bölgelerde keşif. Rastgele olaylar (zehirli ot, ayı saldırısı, değerli bitkiler) ve 10 seviyeli haydutlarla savaşlar var.
- **Savaş:** Her haydut seviyesinin can, güç, dayanıklılık ve hız değerleri bir tabloda tutulur. Oyuncu sinsi saldırı, yüz yüze dövüş veya kaçma arasında seçim yapar. Başarı olasılığı, ozanın becerileri ile haydutun değerlerinden hesaplanır.

## Çalıştırma

```bash
gcc -o ozan ozan.c -lm
./ozan
```

Windows'ta Code::Blocks veya Dev-C++ ile `ozan.c` dosyasını açıp derlemek de yeterli.

## Notlar

Bu, programlamaya başladığım ilk dönemin projesi. Bugün yazsam farklı yapacağım noktalar:

- Oyun durumu global değişkenlerde tutuluyor; bir `struct` içinde toplanması daha düzenli olurdu.
- Menüler birbirini çağırarak ilerliyor (köy meydanı → kamp → köy meydanı ...). Her eylem çağrı yığınını büyütüyor; bir ana döngü ile yazılması gerekirdi.
- Macera fonksiyonu tek başına 2.000 satırdan uzun; bölgeler ve savaş ayrı fonksiyonlara bölünebilirdi.

Paylaşmadan önce yapılan tek değişiklik: güvensiz `gets()` çağrıları, tampon taşmasını önleyen `fgets()` tabanlı bir fonksiyonla değiştirildi.

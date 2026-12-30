# Not Defteri - Ogrenci Not Yonetim Sistemi

Karadeniz Teknik Universitesi | BILB2001 - Yazilim Gelistirme I | 2026-2027 Guz | Proje 1

Not Defteri, ogrenci ve ders kayitlarini yoneten bir C++20 konsol uygulamasidir.
Sinav, odev ve proje puanlarindan ders ortalamasini ve harf notunu hesaplar.
Karnede kredi agirlikli genel ortalamayi (GANO), ders raporunda ise sinifin
not dagilimini gosterir.

**Ekip:** Kevser Aydin, Hatice Beyza Uzuner ve Halimenur Alidayioglu.

## Hazir listeyle ilk deneme

Uygulamayi ilk kez actiginizda her secim ve her bilgi icin ayri ayri Enter'a basin.

| Islem | Menu secimi | Sonraki giris | Beklenen sonuc |
| --- | --- | --- | --- |
| Hazir listeyi yukle | `7` | Gerekmez | `tests/menu.txt` icindeki uc ogrenci, ders ve notlar yuklenir. |
| Ogrencileri listele | `8` | Gerekmez | Uc ogrencinin adi, soyadi ve numarasi gorunur. |
| Karne goster | `5` | `453727` | Kevser Aydin: 82.40, BB, GANO 3.00. |
| Ders raporu al | `6` | `BILB2001` | Ortalama 85.80, en yuksek 90.00, en dusuk 82.40. |
| Programdan cik | `0` | Gerekmez | Program kapanir. |

Bu ornek, bos bir not defteriyle baslar. Onceki kayitlar acildiysa once
`8` ile listeye bakin. Hazir listeyi her acilista yeniden yuklemek gerekmez.
`12` secenegi farkli bir ornek veri kumesi yukler. Iki listede de
`BILB2001` bulundugundan ayni oturumda yalnizca birini yukleyin.

## Kurulum ve calistirma

C++20 destekleyen bir derleyici ve CMake 3.20 veya daha yeni bir surum gerekir.
Harici C++ kutuphanesi gerekmez. Komutlari `CMakeLists.txt` dosyasinin
bulundugu ana klasorde calistirin.

### CLion

1. **File > Open** ile `notdefteri` klasorunu acin ve CMake'in yuklenmesini bekleyin.
2. Calistirma hedefi olarak `uygulama` secin. Klavyeden giris icin
   **Redirect input from** secenegini kapali tutun.
3. **Run** dugmesine basin. Alttaki konsolda menu numarasini girin.

### Windows - PowerShell

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
if (Test-Path .\build\Debug\uygulama.exe) {
    .\build\Debug\uygulama.exe
} else {
    .\build\uygulama.exe
}
```

### Linux ve macOS - Terminal

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
./build/uygulama
```

## Yeni ogrenci ve not girisi

1. **1 - Ogrenci ekle:** Numarayi, adi ve soyadi girin. Alti haneli girislerin
   basina `000` eklenir. Ornegin `111222` ile `000111222` ayni kayittir.
   Diger dokuz haneli numaralari tam girin.
2. **2 - Ders tanimla:** Ders kodunu, adini ve kredisini girin. Ders zaten
   tanimliysa bu adimi atlayin.
3. **3 - Derse kaydet:** Mevcut ogrencinin numarasini ve ders kodunu girin.
   Bu secenek yeni ogrenci olusturmaz.
4. **4 - Not gir:** Ogrenci numarasi ve ders kodundan sonra degerlendirme
   turunu, adini, agirligini ve puan bilgilerini girin.
5. **5 - Karne goster:** Ogrencinin numarasini girin. Agirlik toplami
   %100 olmayan dersler GANO hesabina katilmaz.

**Ornek hesap:** Sinav puani 78, bir gun geciken odevin puani 90 - 10 = 80,
proje puani ise 85 x 0.40 + 90 x 0.60 = 88'dir. Ders ortalamasi
78 x 0.40 + 80 x 0.20 + 88 x 0.40 = **82.40** olur.

## Ek ozellikler

| Madde | Uygulamada nasil kullanilir? |
| --- | --- |
| E1 - Obek | `10` ile istenen sayida ogrenciyi GANO'ya gore onur listesinde gosterir. |
| E2 - Ikili arama agaci | `11` ile derse kayitli ogrencileri soyad, ad ve numara sirasiyla listeler. |
| E3 - Hash tablosu | `9` ile ogrenciyi numarasina gore arar. |
| E4 - Istisnalar | Gecersiz not, bulunamayan ogrenci ve agirlik asimi icin hata mesaji gosterir. |
| E5 - Sablon algoritmalari | `6` ile basari sirasi, kalanlar ve harf notu dagilimini gosterir. |

### Dosyaya kayit ve geri yukleme

Basarili islemler proje ana klasorundeki `kayitlar.txt` dosyasina yazilir.
Uygulama yeniden acildiginda buradaki islemleri sirayla uygulayarak kayitlari
geri getirir. `tests/menu.txt` hazir listedir; elle eklenen kayitlar bu dosyayi degistirmez.

**E6 siniri:** Not turu ayri bir satirda sayisal kodla tutulur
(`1`: sinav, `2`: odev, `3`: proje). Her degerlendirme satiri tur etiketiyle
baslamadigi icin E6 tam olarak tamamlanan maddelere dahil edilmemistir.

Mevcut kayitlari degistirmeden deneme yapmak icin uygulamayi `--gecici`
argumaniyla baslatin. Ornegin Linux ve macOS'ta `./build/uygulama --gecici`
komutunu kullanin. Bu oturumda eski kayitlar okunmaz ve yeni kayitlar diske yazilmaz.

## Testler ve proje dosyalari

CTest, 14 C++ testi ve bir kayit senaryosu calistirir. Kayit senaryosu
ogrenci ekleme, kisa ve tam numarayla arama, ders ve not girisi, programi
yeniden acma ve hazir listeyi yukleme adimlarini ayri bir dosyada sinar.

| Konum | Icerik |
| --- | --- |
| `src/` | Ana program, menu ve siniflarin C++ kaynak dosyalari |
| `include/` | Sinif bildirimleri ve sablonlar |
| `tests/` | Birim testleri, kayit senaryosu ve hazir veri |
| `docs/sinif-diyagrami.png` | UML sinif diyagrami |
| `CMakeLists.txt` | Derleme hedefleri ve test tanimlari |
| `BASLA.txt` | Ilk calistirma kilavuzu |

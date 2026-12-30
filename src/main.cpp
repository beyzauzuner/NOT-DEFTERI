#include "ders_raporu.hpp"
#include "metin.hpp"
#include "not_defteri_hatasi.hpp"
#include "notlar.hpp"
#include "odev.hpp"
#include "ogrenci_bulunamadi.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <utility>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace okul {
namespace {
struct Giris {
    std::istream& girdi;
    std::ostream& cikti;
    bool dosya = false;
    int satirNo = 0;
    std::string komut{};


    std::string alanOku(const std::string& soru) {
        const auto alan = metinOku(soru);
        komut += alan + '\n';
        return alan;
    }

    std::string metinOku(const std::string& soru) {
        cikti << soru;
        std::string satir;
        if (!std::getline(girdi, satir)) throw std::ios_base::failure("Giris sona erdi.");
        ++satirNo;
        if (satirNo == 1 && satir.starts_with("\xEF\xBB\xBF")) satir.erase(0, 3);
        return kirp(satir);
    }

    template<class T>
    T sayiOku(const std::string& soru) {
        while (true) {
            auto satir = metinOku(soru);
            std::replace(satir.begin(), satir.end(), ',', '.');
            std::istringstream deger(satir);
            T sayi{};
            char fazlalik;
            if ((deger >> sayi) && !(deger >> fazlalik)) {
                if (!komut.empty()) komut += satir + '\n';
                return sayi;
            }
            if (dosya) throw std::invalid_argument("Sayi bekleniyordu: " + satir);
            cikti << "Gecersiz giris. Lutfen bir sayi girin.\n";
        }
    }

    
    std::string numaraOku() {
        auto no = metinOku("Ogrenci no (6 veya 9 rakam): ");
        if (no.find_first_not_of("0123456789") != std::string::npos ||
            (no.size() != 6 && no.size() != 9))
            throw std::invalid_argument("Ogrenci numarasi 6 veya 9 rakam olmali.");
        if (no.size() == 6) no = "000" + no;
        if (!komut.empty()) komut += no + '\n';
        return no;
    }

    void ogrenciGir(NotDefteri& nd) {
        const auto no = numaraOku();
        const auto ad = alanOku("Ad: ");
        const auto soyad = alanOku("Soyad: ");
        nd.ogrenciEkle(Ogrenci(no, ad, soyad));
        cikti << "Ogrenci eklendi: " << nd.ogrenci(no) << ". Liste icin 8, aramak icin 9.\n";
    }

    void dersGir(NotDefteri& nd) {
        const auto kod = alanOku("Ders kodu: ");
        const auto ad = alanOku("Ders adi: ");
        const auto kredi = sayiOku<int>("Kredi: ");
        nd.dersEkle(kod, ad, kredi);
        cikti << "Ders tanimlandi.\n";
    }

    void kaydet(NotDefteri& nd) {
        const auto no = numaraOku();
        nd.ogrenci(no);
        const auto kod = alanOku("Ders kodu: ");
        nd.derseKaydet(no, kod);
        cikti << "Derse kayit yapildi.\n";
    }

    std::unique_ptr<Degerlendirme> notOku() {
        const int tur = sayiOku<int>("1) Sinav  2) Odev  3) Proje\nTur: ");
        if (tur < 1 || tur > 3) throw std::invalid_argument("Tur 1, 2 veya 3 olmali.");
        const auto ad = alanOku("Degerlendirme adi: ");
        const double agirlik = sayiOku<double>("Agirlik (%): ");
        if (tur == 1) {
            const auto ham = sayiOku<double>("Sinav puani: ");
            return std::make_unique<Sinav>(ad, agirlik, ham);
        }
        if (tur == 2) {
            const auto ham = sayiOku<double>("Ham puan: ");
            const int gun = sayiOku<int>("Gecikme (gun): ");
            return std::make_unique<Odev>(ad, agirlik, ham, gun);
        }
        const auto rapor = sayiOku<double>("Rapor puani: ");
        const auto sunum = sayiOku<double>("Sunum puani: ");
        return std::make_unique<Proje>(ad, agirlik, rapor, sunum);
    }

    void notGir(NotDefteri& nd) {
        const auto no = numaraOku();
        const auto& karne = nd.karne(no);
        const auto kod = alanOku("Ders kodu: ");
        const auto* once = karne.bul(kod);
        if (!once) throw std::invalid_argument("Once ogrenciyi derse kaydedin.");
        if (once->tamamMi()) throw std::invalid_argument("Ders agirligi zaten %100.");
        cikti << "Kalan agirlik: %" << 100 - once->toplamAgirlik() << '\n';
        const auto& kayit = nd.notGir(no, kod, notOku());
        cikti << "Not eklendi. ";
        if (!kayit.tamamMi())
            cikti << "Uyari: toplam agirlik %" << kayit.toplamAgirlik() << ", %100 olmali.\n";
        else cikti << "Ortalama: " << kayit.ortalama() << "  Harf: "
                       << harfNotu(kayit.ortalama()) << '\n';
    }


    
    void kayitIslemi(int secim, NotDefteri& nd) {
        komut = std::to_string(secim) + '\n';
        switch (secim) {
        case 1: ogrenciGir(nd); break;
        case 2: dersGir(nd); break;
        case 3: kaydet(nd); break;
        case 4: notGir(nd); break;
        case 12:
            nd.ornekVeriEkle();
            cikti << "Ornekler eklendi. Liste icin 8.\n";
            break;
        default: throw std::invalid_argument("Kayit komutu bekleniyordu.");
        }
    }
};

Giris klavye{std::cin, std::cout};

std::string metinOku(const std::string& soru) { return klavye.metinOku(soru); }
template<class T>
T sayiOku(const std::string& soru) { return klavye.sayiOku<T>(soru); }

namespace fs = std::filesystem;


std::string oku(std::istream& dosya, NotDefteri& nd, bool menu) {
    std::ostream sessiz(nullptr);
    Giris liste{dosya, sessiz, true};
    std::string veri;
    try {
        for (;;) {
            liste.komut.clear();
            const int secim = liste.sayiOku<int>("");
            if (secim == 0) break;
            if (menu && secim == 8) continue;
            if (menu && secim == 12) throw std::invalid_argument("Listede 12 kullanilamaz.");
            liste.kayitIslemi(secim, nd);
            veri += liste.komut;
        }
        std::string son;
        while (std::getline(dosya, son)) {
            ++liste.satirNo;
            if (!kirp(son).empty()) throw std::invalid_argument("0 sonrasinda veri var.");
        }
        if (dosya.bad()) throw std::invalid_argument("Okuma hatasi.");
        if (menu && veri.empty()) throw std::invalid_argument("Liste bos.");
    } catch (const std::exception& e) {
        const std::string neden = dosya.eof() ? "Kayit eksik veya 0 ile bitmiyor." : e.what();
        throw std::invalid_argument(std::string(menu ? "menu.txt" : "kayitlar.txt") +
            ", satir " + std::to_string(liste.satirNo) + ": " + neden +
            (menu ? " Veri degismedi. Kayitlari gormek icin 8." : " Dosyanin uzerine yazilmadi."));
    }
    return veri;
}

std::string dosyaOku(const fs::path& yol, NotDefteri& nd, bool menu) {
    std::ifstream dosya(yol);
    if (!dosya) throw std::invalid_argument(menu ? "tests/menu.txt acilamadi." :
                                                    "kayitlar.txt acilamadi.");
    return oku(dosya, nd, menu);
}


void kaydet(const fs::path& yol, const std::string& veri) {
    if (yol.empty()) return; 
    auto gecici = yol;
    gecici += ".tmp";
    std::ofstream dosya(gecici, std::ios::trunc);
    dosya << veri << "0\n";
    dosya.close();
    std::error_code hata;
    if (dosya) fs::rename(gecici, yol, hata);
    if (!dosya || hata)
        throw std::runtime_error("Diske kaydedilemedi. Klasorun yazma iznini kontrol edin.");
    std::cout << "Kaydedildi: " << yol.filename().string() << '\n';
}

void karneGoster(const NotDefteri& nd) {
    const auto no = klavye.numaraOku();
    const auto& ogrenci = nd.ogrenci(no);
    const auto& karne = nd.karne(no);
    std::cout << "\n--- Karne: " << ogrenci << " ---\n";
    if (karne.dersler().empty()) std::cout << "Henuz ders kaydi yok.\n";
    for (const auto& kayit : karne.dersler()) {
        const auto& d = kayit.ders();
        std::cout << d.kod << ' ' << d.ad << " (" << d.kredi << " kredi)\n";
        for (const auto& b : kayit.bilesenler()) {
            std::cout << "  " << b->tur() << " | " << b->ad() << " | %"
                      << b->agirlik() << " | " << b->puan() << b->ayrinti() << '\n';
        }
        if (kayit.tamamMi()) {
            const double ort = kayit.ortalama();
            std::cout << "Ortalama: " << ort << "  Harf: " << harfNotu(ort) << '\n';
        } else {
            std::cout << "Uyari: toplam agirlik %" << kayit.toplamAgirlik()
                      << "/100. Harf notu yok, GANO'ya katilmadi.\n";
        }
    }
    if (karne.notVarMi()) std::cout << "GANO: " << karne.gano() << '\n';
    else std::cout << "GANO: henuz hesaplanmadi.\n";
}

void dersRaporu(const NotDefteri& nd) {
    const auto kod = metinOku("Ders kodu: ");
    const auto& d = nd.ders(kod);
    const DersRaporu r(nd, kod);
    std::cout << "--- " << d.kod << " | " << d.ad << " ---\n"
              << "Kesinlesen: " << r.sirali().size() << "  Eksik: " << r.eksikSayisi() << '\n';
    if (r.sirali().empty()) {
        std::cout << "Henuz kesinlesmis not yok.\n";
        return;
    }
    std::cout << "Ortalama: " << r.ortalama() << "  En yuksek: " << r.enYuksek()
              << "  En dusuk: " << r.enDusuk() << "\nBasari sirasi\n";
    for (const auto& [ort, no] : r.sirali())
        std::cout << nd.ogrenci(no) << " | " << ort << " | " << harfNotu(ort) << '\n';
    const auto kalan = r.kalanlar();
    std::cout << "Kalanlar (FD ve FF): " << kalan.size() << '\n';
    for (const auto& [ort, no] : kalan) std::cout << nd.ogrenci(no) << " | " << ort << '\n';
    std::cout << "Harf notu histogrami\n";
    for (const auto& harf : harfler()) {
        const auto adet = r.adet(harf);
        std::cout << harf << " | " << std::string(adet, '#') << " (" << adet << ")\n";
    }
}

void onurGoster(const NotDefteri& nd) {
    const int n = sayiOku<int>("Kac ogrenci? ");
    if (n <= 0) throw std::invalid_argument("N pozitif olmali.");
    const auto liste = onurListesi(nd, static_cast<std::size_t>(n));
    if (liste.empty()) std::cout << "Kesinlesmis notu olan ogrenci yok.\n";
    for (const auto& [gano, no] : liste)
        std::cout << nd.ogrenci(no) << " | GANO: " << gano << '\n';
}

void menu() {
    std::cout << "\n NotDefteri \n"
              << "1) Ogrenci ekle       2) Ders tanimla      3) Derse kaydet\n"
              << "4) Not gir            5) Karne goster      6) Ders raporu\n"
              << "7) menu.txt yukle     8) Ogrenci listesi   9) Numarayla ara\n"
              << "10) Onur listesi     11) Alfabetik sinif   12) Ornek veri yukle  0) Cikis\n";
}

void calistir(const fs::path& kok, const fs::path& dosya) {
    NotDefteri nd;
    std::string gunluk;
    if (!dosya.empty() && fs::exists(dosya)) {
        gunluk = dosyaOku(dosya, nd, false);
        std::cout << "Onceki kayitlar acildi. Ogrenci listesi icin 8.\n";
    }
    std::cout << std::fixed << std::setprecision(2);
    while (true) {
        menu();
        try {
            klavye.komut.clear();
            const int secim = sayiOku<int>("Seciminiz: ");
            switch (secim) {
            case 0: return;
            case 1: case 2: case 3: case 4: case 12:
                klavye.kayitIslemi(secim, nd);
                gunluk += klavye.komut;
                kaydet(dosya, gunluk);
                break;
            case 5: karneGoster(nd); break;
            case 6: dersRaporu(nd); break;
            case 7: {
                
                NotDefteri yeni;
                std::istringstream onceki(gunluk + "0\n");
                oku(onceki, yeni, false);
                auto ek = dosyaOku(kok / "tests" / "menu.txt", yeni, true);
                gunluk += ek;
                kaydet(dosya, gunluk);
                nd = std::move(yeni);
                std::cout << "menu.txt yuklendi. Liste icin 8, karne icin 5.\n";
                break;
            }
            case 8:
                if (nd.ogrenciler().bosMu()) std::cout << "Henuz ogrenci yok.\n";
                for (const auto& o : nd.ogrenciler()) std::cout << o << '\n';
                break;
            case 9: {
                const auto& o = nd.ogrenci(klavye.numaraOku());
                std::cout << o << '\n';
                break;
            }
            case 10: onurGoster(nd); break;
            case 11: {
                const auto liste = alfabetikSinif(nd, metinOku("Ders kodu: "));
                if (liste.empty()) std::cout << "Bu derse kayitli ogrenci yok.\n";
                for (const auto& no : liste) std::cout << nd.ogrenci(no) << '\n';
                break;
            }
            default: std::cout << "Gecersiz secim. 0-12 arasinda secim yapin.\n";
            }
        } catch (const OgrenciBulunamadi& e) {
            std::cout << "Hata: " << e.what()
                      << ". 8 ile listeleyin. Yeni ogrenci icin 1, menu.txt icin 7.\n";
        } catch (const std::ios_base::failure&) {
            if (std::cin.eof()) return;
            throw;
        } catch (const NotDefteriHatasi& e) {
            std::cout << "Hata: " << e.what() << '\n';
        } catch (const std::invalid_argument& e) {
            std::cout << "Hata: " << e.what() << '\n';
        }
    }
}
}
}

int main(int argc, char* argv[]) {
    try {
        namespace fs = std::filesystem;
        
        auto kok = fs::u8path(__FILE__).parent_path().parent_path();
        if (!fs::is_regular_file(kok / "CMakeLists.txt"))
            kok = fs::absolute(argv[0]).parent_path();
        auto dosya = kok / "kayitlar.txt";
        if (argc == 2 && std::string(argv[1]) == "--gecici") dosya.clear();
        else if (argc == 3 && std::string(argv[1]) == "--dosya") dosya = argv[2];
        okul::calistir(kok, dosya);
    }
    catch (const std::exception& e) {
        std::cerr << "Program durdu: " << e.what() << '\n';
        return 1;
    }
}

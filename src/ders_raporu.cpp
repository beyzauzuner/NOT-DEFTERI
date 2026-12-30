#include "ders_raporu.hpp"
#include "agac.hpp"
#include "algoritmalar.hpp"
#include "notlar.hpp"
#include "obek.hpp"
#include "soyad_anahtari.hpp"
#include <stdexcept>

namespace okul {
    DersRaporu::DersRaporu(const NotDefteri& defter, const std::string& kod) {
        defter.ders(kod);
        for (const auto& o : defter.ogrenciler()) {
            const auto* kayit = defter.karne(o.no()).bul(kod);
            if (!kayit) continue;
            if (kayit->tamamMi()) sonuclar_.emplace_back(kayit->ortalama(), o.no());
            else ++eksik_;
        }
        sirala(sonuclar_, [](const Sonuc& a, const Sonuc& b) {
            return a.first == b.first ? a.second < b.second : a.first > b.first;
        });
    }
    const std::vector<Sonuc>& DersRaporu::sirali() const { return sonuclar_; }
    std::vector<Sonuc> DersRaporu::kalanlar() const {
        return filtrele(sonuclar_, [](const Sonuc& s) { return kaldiMi(s.first); });
    }
    std::size_t DersRaporu::adet(const std::string& harf) const {
        return filtrele(sonuclar_, [&](const Sonuc& s) {
            return harfNotu(s.first) == harf;
        }).size();
    }
    std::size_t DersRaporu::eksikSayisi() const { return eksik_; }
    double DersRaporu::ortalama() const {
        double toplam = 0;
        for (const auto& s : sonuclar_) toplam += s.first;
        return sonuclar_.empty() ? 0.0 : toplam / sonuclar_.size();
    }

double DersRaporu::enYuksek() const {
    if (sonuclar_.empty()) throw std::logic_error("Henuz kesinlesmis not yok.");
    return sonuclar_.front().first;
}
double DersRaporu::enDusuk() const {
    if (sonuclar_.empty()) throw std::logic_error("Henuz kesinlesmis not yok.");
    return sonuclar_.back().first;
}

std::vector<Sonuc> onurListesi(const NotDefteri& defter, std::size_t n) {
    Obek<std::pair<double, std::string>> obek;
    for (const auto& o : defter.ogrenciler()) {
        const auto& k = defter.karne(o.no());
        if (k.notVarMi()) obek.ekle({k.gano(), o.no()});
    }
    std::vector<Sonuc> sonuc;
    while (sonuc.size() < n && !obek.bosMu()) sonuc.push_back(obek.enBuyuguAl());
    return sonuc;
}

std::vector<std::string> alfabetikSinif(const NotDefteri& defter, const std::string& kod) {
    defter.ders(kod);
    Agac<SoyadAnahtari> agac;
    for (const auto& o : defter.ogrenciler())
        if (defter.karne(o.no()).bul(kod)) agac.ekle({&o});
    std::vector<std::string> numaralar;
    agac.icSira([&](const SoyadAnahtari& a) { numaralar.push_back(a.kisi->no()); });
    return numaralar;
}
}

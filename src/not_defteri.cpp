#include "not_defteri.hpp"
#include "sinav.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include <stdexcept>
#include <utility>

namespace okul {
void NotDefteri::ogrenciEkle(Ogrenci o) {
    const auto no = o.no();
    rehber_.ekle(std::move(o));
    karneler_.try_emplace(no);
}
std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod, std::string ad, int kredi) {
    auto yeni = std::make_shared<const DersTanimi>(std::move(kod), std::move(ad), kredi);
    for (const auto& d : dersler_) {
        if (d->kod == yeni->kod) throw std::invalid_argument("Bu ders kodu zaten tanimli.");
    }
    dersler_.push_back(yeni);
    return yeni;
}
std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) if (d->kod == kod) return d;
    throw std::invalid_argument("Ders bulunamadi: " + kod);
}
const DersTanimi& NotDefteri::ders(const std::string& kod) const { return *dersBul(kod); }
const Ogrenci& NotDefteri::ogrenci(const std::string& no) const { return rehber_.bul(no); }
const Liste<Ogrenci>& NotDefteri::ogrenciler() const { return rehber_.tumu(); }
const Karne& NotDefteri::karne(const std::string& no) const {
    rehber_.bul(no);
    return karneler_.at(no);
}
DersKaydi& NotDefteri::derseKaydet(const std::string& no, const std::string& kod) {
    rehber_.bul(no);
    return karneler_.at(no).kaydet(dersBul(kod));
}
DersKaydi& NotDefteri::notGir(const std::string& no, const std::string& kod,
                              std::unique_ptr<Degerlendirme> bilesen) {
    rehber_.bul(no);
    auto& kayit = karneler_.at(no).kayit(kod);
    kayit += std::move(bilesen);
    return kayit;
}

void NotDefteri::ornekVeriEkle() {
    for (const auto& no : {"202612345", "202612346", "202612347"})
        if (rehber_.varMi(no)) throw std::invalid_argument("ornek numara zaten kayitli. Veri degismedi.");
    for (const auto& d : dersler_)
        if (d->kod == "BILB2001" || d->kod == "MAT1001")
            throw std::invalid_argument("ornek ders zaten tanimli. Veri degismedi.");

    dersEkle("BILB2001", "Yazilim Gelistirme I", 5);
    dersEkle("MAT1001", "Matematik I", 3);
    ogrenciEkle(Ogrenci("202612345", "Ayse", "Yilmaz"));
    ogrenciEkle(Ogrenci("202612346", "Emre", "Celik"));
    ogrenciEkle(Ogrenci("202612347", "Deniz", "Arslan"));

    auto& k = derseKaydet("202612345", "BILB2001");
    k += std::make_unique<Sinav>("Ara Sinav", 40, 78);
    k += std::make_unique<Odev>("Lab odevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Donem Projesi", 40, 85, 90);
    derseKaydet("202612346", "BILB2001") += std::make_unique<Sinav>("Sinav", 100, 94);
    derseKaydet("202612347", "BILB2001") += std::make_unique<Sinav>("Sinav", 100, 48);
    derseKaydet("202612346", "MAT1001") += std::make_unique<Sinav>("Sinav", 100, 72);
    derseKaydet("202612347", "MAT1001") += std::make_unique<Sinav>("Sinav", 50, 80);
}
}

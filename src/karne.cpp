#include "karne.hpp"
#include "notlar.hpp"
#include <stdexcept>
#include <utility>

namespace okul {
DersKaydi& Karne::kaydet(std::shared_ptr<const DersTanimi> ders) {
    if (!ders) throw std::invalid_argument("Ders bulunamadi.");
    if (bul(ders->kod)) throw std::invalid_argument("Ogrenci bu derse zaten kayitli.");
    return dersler_.emplace_back(std::move(ders));
}

DersKaydi& Karne::kayit(const std::string& kod) {
    for (auto& k : dersler_) if (k.ders().kod == kod) return k;
    throw std::invalid_argument("Ogrenci bu derse kayitli degil.");
}

const DersKaydi* Karne::bul(const std::string& kod) const {
    for (const auto& k : dersler_) if (k.ders().kod == kod) return &k;
    return nullptr;
}
const std::vector<DersKaydi>& Karne::dersler() const { return dersler_; }

bool Karne::notVarMi() const {
    for (const auto& k : dersler_) if (k.tamamMi()) return true;
    return false;
}

double Karne::gano() const {
    double puan = 0, kredi = 0;
    for (const auto& k : dersler_) {
        if (!k.tamamMi()) continue; 
        puan += katsayi(k.ortalama()) * k.ders().kredi;
        kredi += k.ders().kredi;
    }
    return kredi == 0 ? 0.0 : puan / kredi;
}
}

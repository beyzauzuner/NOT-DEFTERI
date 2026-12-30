#include "ders_kaydi.hpp"
#include "agirlik_hatasi.hpp"
#include "gecersiz_not.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>

namespace okul {
namespace {
constexpr double tolerans = 1e-8;
}
DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders) : ders_(std::move(ders)) {
    if (!ders_) throw std::invalid_argument("Ders tanimi bulunamadi.");
}
DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> notKalemi) {
    if (!notKalemi) throw GecersizNot("Bos degerlendirme eklenemez.");
    const double yeniToplam = toplamAgirlik_ + notKalemi->agirlik();
    if (tamamMi() || yeniToplam > 100.0 + tolerans)
        throw AgirlikHatasi("Toplam agirlik %100'u asamaz. Not eklenmedi.");
    bilesenler_.push_back(std::move(notKalemi));
    toplamAgirlik_ = yeniToplam;
    return *this;
}
const DersTanimi& DersKaydi::ders() const { return *ders_; }
const std::vector<std::unique_ptr<Degerlendirme>>& DersKaydi::bilesenler() const {
    return bilesenler_;
}
double DersKaydi::toplamAgirlik() const { return toplamAgirlik_; }
bool DersKaydi::tamamMi() const { return std::abs(toplamAgirlik_ - 100.0) < tolerans; }

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) toplam += d->puan() * d->agirlik() / 100.0;
    return toplam;
}
}


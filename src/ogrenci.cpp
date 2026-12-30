#include "ogrenci.hpp"
#include "metin.hpp"
#include <ostream>
#include <stdexcept>
#include <utility>

namespace okul {
Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
    : no_(std::move(no)), ad_(kirp(ad)), soyad_(kirp(soyad)) {
    if (!gecerliMi()) {
        throw std::invalid_argument("Numara 9 rakam olmali; ad ve soyad bos olamaz.");
    }
}
const std::string& Ogrenci::no() const { return no_; }
const std::string& Ogrenci::ad() const { return ad_; }
const std::string& Ogrenci::soyad() const { return soyad_; }

bool Ogrenci::gecerliMi(const std::string& no, const std::string& ad,
                        const std::string& soyad) {
    return no.size() == 9 && no.find_first_not_of("0123456789") == std::string::npos
        && !kirp(ad).empty() && !kirp(soyad).empty();
}
bool Ogrenci::gecerliMi() const { return gecerliMi(no_, ad_, soyad_); }
bool Ogrenci::operator==(const Ogrenci& diger) const { return no_ == diger.no_; }
std::strong_ordering Ogrenci::operator<=>(const Ogrenci& diger) const {
    return no_ <=> diger.no_;
}
std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    return os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
}
}

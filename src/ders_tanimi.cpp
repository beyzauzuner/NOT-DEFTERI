#include "ders_tanimi.hpp"
#include "metin.hpp"
#include <stdexcept>

namespace okul {
DersTanimi::DersTanimi(std::string kod, std::string ad, int kredi)
    : kod(kirp(kod)), ad(kirp(ad)), kredi(kredi) {
    if (this->kod.empty() || this->ad.empty() || kredi <= 0)
        throw std::invalid_argument("Ders kodu ve adi dolu, kredi pozitif olmali.");
}
}


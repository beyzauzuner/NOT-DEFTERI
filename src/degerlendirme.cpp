#include "degerlendirme.hpp"
#include "agirlik_hatasi.hpp"
#include "gecersiz_not.hpp"
#include "metin.hpp"
#include <cmath>

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(kirp(ad)), agirlik_(agirlik) {

    if (ad_.empty()) {
        throw GecersizNot("Degerlendirme adi bos olamaz.");
    }

    if (!std::isfinite(agirlik) || agirlik <= 0 || agirlik > 100) {
        throw AgirlikHatasi("Agirlik 0'dan buyuk ve en fazla 100 olmali.");
    }
}

double Degerlendirme::dogrula(double puan) {
    if (!std::isfinite(puan) || puan < 0 || puan > 100) {
        throw GecersizNot("Puan 0 ile 100 arasinda olmali.");
    }

    return puan;
}

const std::string& Degerlendirme::ad() const {
    return ad_;
}

double Degerlendirme::agirlik() const {
    return agirlik_;
}

std::string Degerlendirme::ayrinti() const {
    return {};
}

}

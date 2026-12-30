#include "odev.hpp"
#include "gecersiz_not.hpp"
#include <algorithm>
#include <sstream>
#include <utility>

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      ham_(dogrula(ham)),
      gecikmeGun_(gecikmeGun) {

    if (gecikmeGun < 0) {
        throw GecersizNot("Gecikme gunu negatif olamaz.");
    }
}

double Odev::puan() const {
    return std::max(0.0, ham_ - 10.0 * gecikmeGun_);
}

std::string Odev::tur() const {
    return "Odev";
}

std::string Odev::ayrinti() const {
    std::ostringstream os;
    os << " (ham " << ham_ << ", "
       << gecikmeGun_ << " gun gecikme)";
    return os.str();
}

}

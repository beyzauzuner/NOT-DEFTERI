#include "proje.hpp"
#include <sstream>
#include <utility>

namespace okul {
Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik), rapor_(dogrula(rapor)), sunum_(dogrula(sunum)) {}

double Proje::puan() const { return (40 * rapor_ + 60 * sunum_) / 100; }
std::string Proje::tur() const { return "Proje"; }
std::string Proje::ayrinti() const {
    std::ostringstream os;
    os << " (rapor " << rapor_ << ", sunum " << sunum_ << ')';
    return os.str();
}
}


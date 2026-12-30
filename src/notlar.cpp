#include "notlar.hpp"
#include "gecersiz_not.hpp"
#include <cmath>

namespace okul {
namespace {
constexpr double esikler[] = {90, 85, 80, 75, 70, 65, 60, 50, 0};
constexpr double katsayilar[] = {4, 3.5, 3, 2.5, 2, 1.5, 1, 0.5, 0};
std::size_t sira(double ortalama) {
    const double x = std::round(ortalama * 100.0) / 100.0;
    if (!std::isfinite(x) || x < 0 || x > 100) throw GecersizNot("Gecersiz ortalama.");
    std::size_t i = 0;
    while (x < esikler[i]) ++i;
    return i;
}
}
const std::vector<std::string>& harfler() {
    static const std::vector<std::string> tablo =
        {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
    return tablo;
}
std::string harfNotu(double ortalama) { return harfler()[sira(ortalama)]; }
double katsayi(double ortalama) { return katsayilar[sira(ortalama)]; }
bool kaldiMi(double ortalama) { return katsayi(ortalama) < 1.0; }
}

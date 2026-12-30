#ifndef OKUL_KONTROL_HPP
#define OKUL_KONTROL_HPP
#include <cmath>
#include <stdexcept>
#include <string>

#define KONTROL(kosul) do { if (!(kosul)) throw std::runtime_error( \
    std::string(__FILE__) + ":" + std::to_string(__LINE__) + " -> " #kosul); } while (false)

namespace okul {
inline bool yakin(double a, double b) {
    return std::abs(a - b) < 1e-8;
}

template<class Hata, class Islem>
void hataBekle(Islem islem) {
    try { islem(); }
    catch (const Hata&) { return; }
    throw std::runtime_error("Beklenen istisna gelmedi.");
}
}
#endif

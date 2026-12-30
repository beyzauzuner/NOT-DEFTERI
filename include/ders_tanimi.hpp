#ifndef OKUL_DERS_TANIMI_HPP
#define OKUL_DERS_TANIMI_HPP
#include <string>

namespace okul {
struct DersTanimi {
    DersTanimi(std::string kod, std::string ad, int kredi);
    std::string kod;
    std::string ad;
    int kredi;
};
}
#endif


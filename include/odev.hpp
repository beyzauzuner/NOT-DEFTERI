#ifndef OKUL_ODEV_HPP
#define OKUL_ODEV_HPP

#include "degerlendirme.hpp"

namespace okul {

class Odev final : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);

    double puan() const override;
    std::string tur() const override;
    std::string ayrinti() const override;

private:
    double ham_;
    int gecikmeGun_;
};

}

#endif

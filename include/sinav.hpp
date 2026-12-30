#ifndef OKUL_SINAV_HPP
#define OKUL_SINAV_HPP

#include "degerlendirme.hpp"

namespace okul {

class Sinav final : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double ham);
    double puan() const override;
    std::string tur() const override;

private:
    double ham_;
};

}

#endif

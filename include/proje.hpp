#ifndef OKUL_PROJE_HPP
#define OKUL_PROJE_HPP

#include "degerlendirme.hpp"

namespace okul {

class Proje final : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double rapor, double sunum);

    double puan() const override;
    std::string tur() const override;
    std::string ayrinti() const override;

private:
    double rapor_, sunum_;
};

}

#endif

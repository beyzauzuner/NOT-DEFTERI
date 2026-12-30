#ifndef OKUL_KARNE_HPP
#define OKUL_KARNE_HPP
#include "ders_kaydi.hpp"
#include <vector>

namespace okul {
class Karne {
public:
    DersKaydi& kaydet(std::shared_ptr<const DersTanimi> ders);
    DersKaydi& kayit(const std::string& kod);
    const DersKaydi* bul(const std::string& kod) const;
    const std::vector<DersKaydi>& dersler() const;
    bool notVarMi() const;
    double gano() const;
private:
    std::vector<DersKaydi> dersler_;
};
}
#endif


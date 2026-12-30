#ifndef OKUL_DERS_KAYDI_HPP
#define OKUL_DERS_KAYDI_HPP
#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"
#include <memory>
#include <vector>

namespace okul {
class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> notKalemi);
    const DersTanimi& ders() const;
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const;
    double toplamAgirlik() const;
    bool tamamMi() const;
    double ortalama() const;
private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
    double toplamAgirlik_ = 0;
};
}
#endif


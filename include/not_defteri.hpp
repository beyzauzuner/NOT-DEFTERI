#ifndef OKUL_NOT_DEFTERI_HPP
#define OKUL_NOT_DEFTERI_HPP
#include "karne.hpp"
#include "ogrenci_rehberi.hpp"
#include <unordered_map>

namespace okul {
class NotDefteri {
public:
    void ogrenciEkle(Ogrenci ogrenci);
    std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad, int kredi);
    DersKaydi& derseKaydet(const std::string& no, const std::string& kod);
    DersKaydi& notGir(const std::string& no, const std::string& kod,
                      std::unique_ptr<Degerlendirme> bilesen);
    const Ogrenci& ogrenci(const std::string& no) const;
    const Liste<Ogrenci>& ogrenciler() const;
    const DersTanimi& ders(const std::string& kod) const;
    const Karne& karne(const std::string& no) const;
    void ornekVeriEkle();
private:
    OgrenciRehberi rehber_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::unordered_map<std::string, Karne> karneler_;
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
};
}
#endif


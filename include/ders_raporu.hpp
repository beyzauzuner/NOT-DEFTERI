#ifndef OKUL_DERS_RAPORU_HPP
#define OKUL_DERS_RAPORU_HPP
#include "not_defteri.hpp"
#include <utility>
#include <vector>

namespace okul {
using Sonuc = std::pair<double, std::string>; 

class DersRaporu {
public:
    DersRaporu(const NotDefteri& defter, const std::string& kod);
    const std::vector<Sonuc>& sirali() const;
    std::vector<Sonuc> kalanlar() const;
    std::size_t adet(const std::string& harf) const;
    std::size_t eksikSayisi() const;
    double ortalama() const;
    double enYuksek() const;
    double enDusuk() const;
private:
    std::vector<Sonuc> sonuclar_;
    std::size_t eksik_ = 0;
};
std::vector<Sonuc> onurListesi(const NotDefteri& defter, std::size_t n);
std::vector<std::string> alfabetikSinif(const NotDefteri& defter, const std::string& kod);
}
#endif


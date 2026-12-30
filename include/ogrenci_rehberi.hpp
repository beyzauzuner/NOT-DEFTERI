#ifndef OKUL_OGRENCI_REHBERI_HPP
#define OKUL_OGRENCI_REHBERI_HPP

#include "liste.hpp"
#include "ogrenci.hpp"
#include <unordered_map>

namespace okul {

class OgrenciRehberi {
public:
    void ekle(Ogrenci ogrenci);
    const Ogrenci& bul(const std::string& no) const;
    bool varMi(const std::string& no) const;
    const Liste<Ogrenci>& tumu() const;

private:
    Liste<Ogrenci> ogrenciler_;

    
    std::unordered_map<std::string, const Ogrenci*> dizin_;
};

}

#endif

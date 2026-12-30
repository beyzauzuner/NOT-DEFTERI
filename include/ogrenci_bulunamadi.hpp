#ifndef OKUL_OGRENCI_BULUNAMADI_HPP
#define OKUL_OGRENCI_BULUNAMADI_HPP

#include "not_defteri_hatasi.hpp"
#include <string>

namespace okul {

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& mesaj);
};

}

#endif

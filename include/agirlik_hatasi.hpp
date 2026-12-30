#ifndef OKUL_AGIRLIK_HATASI_HPP
#define OKUL_AGIRLIK_HATASI_HPP

#include "not_defteri_hatasi.hpp"
#include <string>

namespace okul {

class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& mesaj);
};

}

#endif

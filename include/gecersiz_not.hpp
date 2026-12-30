#ifndef OKUL_GECERSIZ_NOT_HPP
#define OKUL_GECERSIZ_NOT_HPP

#include "not_defteri_hatasi.hpp"
#include <string>

namespace okul {

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& mesaj);
};

}

#endif

#include "not_defteri_hatasi.hpp"

namespace okul {

NotDefteriHatasi::NotDefteriHatasi(const std::string& mesaj)
    : std::runtime_error(mesaj) {}

}

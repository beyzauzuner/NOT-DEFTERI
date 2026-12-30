#include "../include/metin.hpp"

namespace okul {

std::string kirp(const std::string& metin) {

    const auto ilk =
        metin.find_first_not_of(" \t\n\r\v\f");

    if (ilk == std::string::npos)
        return {};

    const auto son =
        metin.find_last_not_of(" \t\n\r\v\f");

    return metin.substr(ilk, son - ilk + 1);
}

}

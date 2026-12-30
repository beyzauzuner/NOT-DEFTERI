#ifndef OKUL_NOT_DEFTERI_HATASI_HPP
#define OKUL_NOT_DEFTERI_HATASI_HPP

#include <stdexcept>
#include <string>

namespace okul {

class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& mesaj);
};

}

#endif

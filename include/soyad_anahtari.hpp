#ifndef OKUL_SOYAD_ANAHTARI_HPP
#define OKUL_SOYAD_ANAHTARI_HPP

#include "ogrenci.hpp"

namespace okul {


struct SoyadAnahtari {
    const Ogrenci* kisi;
};

bool operator<(const SoyadAnahtari& sol, const SoyadAnahtari& sag);

}

#endif

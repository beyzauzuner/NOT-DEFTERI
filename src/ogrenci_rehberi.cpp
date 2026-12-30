#include "ogrenci_rehberi.hpp"
#include "ogrenci_bulunamadi.hpp"
#include <stdexcept>
#include <utility>

namespace okul {

void OgrenciRehberi::ekle(Ogrenci ogrenci) {
    if (varMi(ogrenci.no())) {
        throw std::invalid_argument(
            "Bu ogrenci numarasi zaten kayitli."
        );
    }

    const auto& kayit = ogrenciler_.ekleSona(std::move(ogrenci));
    dizin_.emplace(kayit.no(), &kayit);
}

const Ogrenci& OgrenciRehberi::bul(const std::string& no) const {
    const auto it = dizin_.find(no);

    if (it == dizin_.end()) {
        throw OgrenciBulunamadi("Ogrenci bulunamadi: " + no);
    }

    return *it->second;
}

bool OgrenciRehberi::varMi(const std::string& no) const {
    return dizin_.contains(no);
}

const Liste<Ogrenci>& OgrenciRehberi::tumu() const {
    return ogrenciler_;
}

}

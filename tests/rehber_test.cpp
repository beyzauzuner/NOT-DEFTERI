#include "ogrenci_rehberi.hpp"
#include "ogrenci_bulunamadi.hpp"
#include "kontrol.hpp"
#include <string>
#include <stdexcept>

int main() {
    using namespace okul;

    OgrenciRehberi r;

    hataBekle<OgrenciBulunamadi>([&] {
        r.bul("999999999");
    });

    r.ekle(Ogrenci("100000000", "Ayse", "Yilmaz"));

    const auto* adres = &r.bul("100000000");

    for (int i = 1; i <= 1500; ++i) {
        r.ekle(Ogrenci(
            std::to_string(100000000 + i),
            "Derya",
            "Ada"
        ));
    }

    KONTROL(&r.bul("100000000") == adres);
    KONTROL(adres->ad() == "Ayse");

    KONTROL(&*r.tumu().begin() == adres);

    KONTROL(r.bul("100001500").soyad() == "Ada");

    hataBekle<std::invalid_argument>([&] {
        r.ekle(Ogrenci("100000000", "Ada", "Ada"));
    });

    KONTROL(r.bul("100000000").ad() == "Ayse");
}

#include "agac.hpp"
#include "soyad_anahtari.hpp"
#include "kontrol.hpp"
#include <vector>

int main() {
    using namespace okul;

    const Ogrenci a("100000001", "Fatma", "Sen");
    const Ogrenci b("100000002", "Ahmet", "Sen");
    const Ogrenci c("100000003", "Seda", "Oz");

    KONTROL(a < b && b < c);

    Agac<SoyadAnahtari> agac;
    std::vector<std::string> sira;

    auto oku = [&](const SoyadAnahtari& k) {
        sira.push_back(k.kisi->no());
    };

    agac.icSira(oku);
    KONTROL(sira.empty());

    agac.ekle({&a});
    agac.ekle({&c});
    agac.ekle({&b});

    agac.icSira(oku);

    KONTROL(sira.size() == 3);
    KONTROL(sira[0] == c.no() &&
            sira[1] == b.no() &&
            sira[2] == a.no());
}

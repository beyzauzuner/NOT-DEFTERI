#include "liste.hpp"
#include "kontrol.hpp"
#include <type_traits>
#include <utility>

int main() {
    using namespace okul;

    Liste<int> sayilar;
    const auto& salt = sayilar;

    static_assert(std::is_same_v<decltype(*salt.begin()), const int&>);
    KONTROL(salt.begin() == salt.end());

    int& ilk = sayilar.ekleSona(3);
    KONTROL(*salt.begin() == 3);

    sayilar.ekleSona(7);

    for (auto& deger : sayilar) {
        ++deger;
    }

    KONTROL(ilk == 4);

    int beklenen = 4;
    for (const auto& x : salt) {
        KONTROL(x == beklenen);
        beklenen += 4;
    }

    KONTROL(beklenen == 12);

    Liste<int> b(std::move(sayilar));
    sayilar.ekleSona(9);
    KONTROL(*sayilar.begin() == 9);

    sayilar = std::move(b);
    KONTROL(*sayilar.begin() == 4 && b.bosMu());

    for (int i = 0; i < 5000; ++i) {
        sayilar.ekleSona(i);
    }
}

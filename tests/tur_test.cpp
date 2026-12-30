#include "sinav.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "gecersiz_not.hpp"
#include "agirlik_hatasi.hpp"
#include "kontrol.hpp"
#include <limits>
#include <type_traits>

int main() {
    using namespace okul;

    static_assert(std::is_abstract_v<Degerlendirme>);
    static_assert(std::has_virtual_destructor_v<Degerlendirme>);

    KONTROL(Sinav("Sinav", 100, 0).puan() == 0);
    KONTROL(Sinav("Sinav", 100, 100).puan() == 100);

    KONTROL(Odev("Lab", 20, 90, 1).puan() == 80);
    KONTROL(Odev("Lab", 20, 12, 3).puan() == 0);

    KONTROL(Proje("P", 40, 85, 90).puan() == 88);
    KONTROL(Proje("P", 40, 100, 0).puan() == 40);
    KONTROL(Proje("P", 40, 0, 100).puan() == 60);

    hataBekle<GecersizNot>([] {
        Sinav("X", 20, 101);
    });

    hataBekle<GecersizNot>([] {
        Sinav("X", 20, std::numeric_limits<double>::quiet_NaN());
    });

    hataBekle<GecersizNot>([] {
        Proje("X", 20, -1, 100);
    });

    hataBekle<GecersizNot>([] {
        Odev("X", 20, 80, -1);
    });

    hataBekle<GecersizNot>([] {
        Sinav(" ", 20, 90);
    });

    hataBekle<AgirlikHatasi>([] {
        Sinav("X", 0, 90);
    });

    hataBekle<AgirlikHatasi>([] {
        Sinav("X", 101, 90);
    });
}

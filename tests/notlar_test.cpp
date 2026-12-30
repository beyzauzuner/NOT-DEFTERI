#include "notlar.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;

    const double alt[] = {90, 85, 80, 75, 70, 65, 60, 50, 0};
    const char* harf[] = {
        "AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"
    };

    for (int i = 0; i < 9; ++i) {
        KONTROL(harfNotu(alt[i]) == harf[i]);
        KONTROL(yakin(katsayi(alt[i]), 4.0 - 0.5 * i));

        if (i < 8) {
            KONTROL(harfNotu(alt[i] - 0.01) == harf[i + 1]);
        }
    }

    KONTROL(harfNotu(89.99999999) == "AA");
    KONTROL(harfNotu(82.4) == "BB" && harfNotu(49.9) == "FF");
    KONTROL(kaldiMi(59.99) && !kaldiMi(60));
}

#include "ogrenci.hpp"
#include "kontrol.hpp"
#include <sstream>

int main() {
    using namespace okul;
    KONTROL(!Ogrenci::gecerliMi("12", "", "Yilmaz"));
    KONTROL(!Ogrenci::gecerliMi("20261234a", "A", "B"));
    KONTROL(!Ogrenci::gecerliMi("202612345", "  ", "B"));
    KONTROL(!Ogrenci::gecerliMi("202612345", "A", "\t"));
    hataBekle<std::invalid_argument>([] { Ogrenci("12", "", "Yilmaz"); });
    const Ogrenci a("202612345", " Ayse ", "Yilmaz");
    KONTROL(a.gecerliMi());
    KONTROL(a == Ogrenci("202612345", "Baska", "isim"));
    KONTROL(Ogrenci("012345678", "Zeynep", "Oz") < a);
    std::ostringstream cikti;
    cikti << a;
    KONTROL(cikti.str() == "Ayse Yilmaz (202612345)");
}

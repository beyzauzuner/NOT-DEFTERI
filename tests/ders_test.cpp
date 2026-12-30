#include "ders_kaydi.hpp"
#include "sinav.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "agirlik_hatasi.hpp"
#include "gecersiz_not.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;
    hataBekle<std::invalid_argument>([] { DersTanimi("K","Ders",0); });
    hataBekle<std::invalid_argument>([] { DersKaydi bos(nullptr); });
    auto ders = std::make_shared<const DersTanimi>("BILB2001", "YG I", 5);
    DersKaydi k(ders), diger(ders);
    KONTROL(&k.ders() == &diger.ders());
    KONTROL(!k.tamamMi() && k.ortalama() == 0);
    hataBekle<GecersizNot>([&] { k += nullptr; });
    auto vize = std::make_unique<Sinav>("Ara Sinav", 40, 78);
    k += std::move(vize);
    KONTROL(!vize && !k.tamamMi() && yakin(k.ortalama(), 31.2));
    k += std::make_unique<Odev>("Lab", 20, 90, 1);
    hataBekle<AgirlikHatasi>([&] { k += std::make_unique<Sinav>("F",41,80); });
    KONTROL(k.toplamAgirlik() == 60 && k.bilesenler().size() == 2);
    k += std::make_unique<Proje>("P", 40, 85, 90);
    KONTROL(k.tamamMi() && yakin(k.ortalama(),82.4));
    KONTROL(diger.bilesenler().empty());
    diger += std::make_unique<Sinav>("A",33.3,90);
    diger += std::make_unique<Sinav>("B",66.7,90);
    KONTROL(diger.tamamMi() && yakin(diger.ortalama(),90));
}


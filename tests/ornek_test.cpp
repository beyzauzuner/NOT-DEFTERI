#include "not_defteri.hpp"
#include "ogrenci_bulunamadi.hpp"
#include "sinav.hpp"
#include "notlar.hpp"
#include "kontrol.hpp"
#include <sstream>

int main() {
    using namespace okul;
    NotDefteri nd;
    hataBekle<OgrenciBulunamadi>([&] { nd.karne("123456789"); });
    nd.ornekVeriEkle();
    const auto& k = nd.karne("202612345");
    const auto* d = k.bul("BILB2001");
    KONTROL(k.dersler().size() == 1 && d && d->tamamMi());
    KONTROL(d->bilesenler().size() == 3);
    KONTROL(yakin(d->ortalama(), 82.4) && harfNotu(d->ortalama()) == "BB");
    KONTROL(yakin(k.gano(), 3.0));
    KONTROL(&d->ders() == &nd.ders("BILB2001"));
    KONTROL(&d->ders() == &nd.karne("202612346").bul("BILB2001")->ders());
    KONTROL(yakin(nd.karne("202612346").gano(), 3.25));
    KONTROL(nd.karne("202612347").gano() == 0);
    hataBekle<std::invalid_argument>([&] { nd.ornekVeriEkle(); });
    hataBekle<std::invalid_argument>([&] { nd.dersEkle("BILB2001","Diger",1); });
    hataBekle<std::invalid_argument>([&] { nd.derseKaydet("202612345","BILB2001"); });
    hataBekle<std::invalid_argument>([&] { nd.derseKaydet("202612345","BOS"); });
    hataBekle<std::invalid_argument>([&] {
        nd.notGir("202612345", "MAT1001", std::make_unique<Sinav>("Vize", 50, 88));
    });
    std::ostringstream numaralar;
    for (const auto& o : nd.ogrenciler()) numaralar << o.no();
    KONTROL(numaralar.str() == "202612345202612346202612347");
    NotDefteri c;
    c.dersEkle("MAT1001", "Baska ders", 1);
    hataBekle<std::invalid_argument>([&] { c.ornekVeriEkle(); });
    KONTROL(c.ogrenciler().bosMu());
    KONTROL(c.ders("MAT1001").kredi == 1);
}

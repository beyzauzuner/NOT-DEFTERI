#include "karne.hpp"
#include "sinav.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;
    Karne k;
    KONTROL(k.gano() == 0 && !k.notVarMi());
    auto d = std::make_shared<const DersTanimi>("A","A dersi",5);
    k.kaydet(d) += std::make_unique<Sinav>("Tek sinav",100,95);
    KONTROL(k.gano() == 4.0);
    hataBekle<std::invalid_argument>([&] { k.kaydet(d); });
    auto e = std::make_shared<const DersTanimi>("B","B dersi",3);
    k.kaydet(e) += std::make_unique<Sinav>("Vize",50,70);
    KONTROL(k.gano() == 4.0);
    k.kayit("B") += std::make_unique<Sinav>("Final",50,70);
    KONTROL(yakin(k.gano(), 3.25)); 
    auto f = std::make_shared<const DersTanimi>("C","C dersi",2);
    k.kaydet(f) += std::make_unique<Sinav>("Sinav",100,0);
    KONTROL(yakin(k.gano(), 2.6)); 
    KONTROL(!k.bul("D"));
}

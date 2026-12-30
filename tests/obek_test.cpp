#include "ders_raporu.hpp"
#include "obek.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;
    Obek<int> h;
    hataBekle<std::out_of_range>([&] { h.enBuyuguAl(); });
    for (int x : {7,3,5,11,2,8,1,3}) h.ekle(x);
    for (int x : {11,8,7,5,3,3,2,1}) KONTROL(h.enBuyuguAl()==x);
    KONTROL(h.bosMu());
    NotDefteri nd;
    KONTROL(onurListesi(nd, 10).empty());
    nd.ornekVeriEkle();
    nd.ogrenciEkle(Ogrenci("001111111","Seda","Ucar"));
    KONTROL(onurListesi(nd,0).empty());
    KONTROL(onurListesi(nd,1).front().second=="202612346");
    auto ilk = onurListesi(nd,99);
    KONTROL(ilk.size()==3 && ilk[1].second=="202612345" && ilk[2].first==0);
}


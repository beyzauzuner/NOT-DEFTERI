#include "ders_raporu.hpp"
#include "sinav.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;
    NotDefteri nd;
    nd.dersEkle("BOS","Baslangic",1);
    const DersRaporu bos(nd, "BOS");
    KONTROL(bos.sirali().empty() && bos.ortalama() == 0 && bos.kalanlar().empty());
    hataBekle<std::logic_error>([&] { bos.enYuksek(); });
    hataBekle<std::invalid_argument>([&] { DersRaporu r(nd, "YOK"); });
    nd.ornekVeriEkle();
    const DersRaporu r(nd, "BILB2001");
    KONTROL(yakin(r.ortalama(), 74.8) && r.enYuksek() == 94 && r.enDusuk() == 48);
    KONTROL(r.sirali().size() == 3 && r.sirali()[1].second == "202612345");
    KONTROL(r.adet("AA")==1 && r.adet("BB")==1 && r.adet("FF")==1 && r.adet("CC")==0);
    KONTROL(r.kalanlar().size() == 1 && r.kalanlar()[0].second == "202612347");
    const DersRaporu mat(nd,"MAT1001");
    KONTROL(mat.eksikSayisi()==1 && mat.sirali().size()==1 && mat.ortalama()==72);
    KONTROL(mat.enDusuk() == mat.enYuksek());
    nd.derseKaydet("202612345","BOS") += std::make_unique<Sinav>("A",100,59.9999);
    nd.derseKaydet("202612346","BOS") += std::make_unique<Sinav>("A",100,59);
    const DersRaporu sinir(nd,"BOS");
    KONTROL(sinir.kalanlar().size()==1 && sinir.adet("DD")==1 && sinir.adet("FD")==1);
}


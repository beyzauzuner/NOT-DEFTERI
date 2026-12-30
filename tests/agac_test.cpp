#include "ders_raporu.hpp"
#include "kontrol.hpp"

int main() {
    using namespace okul;
    NotDefteri nd;
    nd.dersEkle("S","Sinif",3);
    KONTROL(alfabetikSinif(nd,"S").empty());
    int no=100000000;
    for (auto soyad : {"Ipek","Cag","Isik","Cakir","Ari","Cem","CAG","Oz","Unal","Sari","Sen"}) {
        const auto s=std::to_string(++no);
        nd.ogrenciEkle(Ogrenci(s,"Ada",soyad));
        nd.derseKaydet(s,"S");
    }
    nd.ogrenciEkle(Ogrenci("200000000","Omer","Abaci"));
    const auto liste=alfabetikSinif(nd,"S");
    const int sira[] = {5,2,7,4,6,1,3,8,10,11,9};
    KONTROL(liste.size()==11);
    for (std::size_t i=0;i<liste.size();++i)
        KONTROL(liste[i]==std::to_string(100000000+sira[i]));
}


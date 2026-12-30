#include "algoritmalar.hpp"
#include "obek.hpp"
#include "kontrol.hpp"
#include <functional>

int main() {
    using namespace okul;
    std::vector<int> notlar;
    sirala(notlar, std::greater<int>{});
    KONTROL(notlar.empty());
    notlar = {41, 90, 60, 59, 90};
    sirala(notlar, std::greater<int>{});
    KONTROL(notlar == std::vector<int>({90,90,60,59,41}));
    const auto kalan = filtrele(notlar, [](int x) { return x < 60; });
    KONTROL(kalan == std::vector<int>({59,41}));
    KONTROL(notlar.size() == 5);
    Obek<std::pair<double,std::string>> h;
    h.ekle({3.0,"1"});
    h.ekle({3.0,"2"});
    KONTROL(h.enBuyuguAl().second == "2");
    KONTROL(h.enBuyuguAl().second == "1");
    KONTROL(h.bosMu());
}


#ifndef OKUL_ALGORITMALAR_HPP
#define OKUL_ALGORITMALAR_HPP
#include <utility>
#include <vector>
namespace okul {
template<class T, class Once>
void sirala(std::vector<T>& liste, Once once) {
    for (std::size_t i = 1; i < liste.size(); ++i) {
        std::size_t j = i;
        while (j > 0 && once(liste[j], liste[j-1])) {
            std::swap(liste[j], liste[j-1]);
            --j;
        }
    }
}

template<class T, class Kosul>
std::vector<T> filtrele(const std::vector<T>& liste, Kosul uygun) {
    std::vector<T> sonuc;
    for (const auto& eleman : liste)
        if (uygun(eleman)) sonuc.push_back(eleman);
    return sonuc;
}
}
#endif


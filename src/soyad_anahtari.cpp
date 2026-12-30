#include "soyad_anahtari.hpp"
#include <string_view>
#include <tuple>
#include <vector>

namespace okul {
namespace {


std::vector<int> anahtar(std::string_view s) {
    static const std::string_view alfabe[] = {
        "  ", "Aa", "Bb", "Cc", "Dd", "Ee", "Ff", "Gg", "Hh",
        "Ii", "Jj", "Kk", "Ll", "Mm", "Nn", "Oo", "Pp", "Qq",
        "Rr", "Ss", "Tt", "Uu", "Vv", "Ww", "Xx", "Yy", "Zz"
    };

    std::vector<int> sonuc;

    while (!s.empty()) {
        std::size_t boy = 1;

        while (boy < s.size() &&
               (static_cast<unsigned char>(s[boy]) & 0xC0) == 0x80) {
            ++boy;
        }

        const auto harf = s.substr(0, boy);
        int sira = 0;

        for (auto grup : alfabe) {
            if (grup.find(harf) != std::string_view::npos) {
                break;
            }

            ++sira;
        }

        sonuc.push_back(sira);
        s.remove_prefix(boy);
    }

    return sonuc;
}

}

bool operator<(const SoyadAnahtari& sol, const SoyadAnahtari& sag) {
    const auto& a = *sol.kisi;
    const auto& b = *sag.kisi;

    return std::tuple{anahtar(a.soyad()), anahtar(a.ad()), a.no()}
         < std::tuple{anahtar(b.soyad()), anahtar(b.ad()), b.no()};
}

}

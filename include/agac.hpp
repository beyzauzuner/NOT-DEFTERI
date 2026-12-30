#ifndef OKUL_AGAC_HPP
#define OKUL_AGAC_HPP

#include <memory>
#include <utility>

namespace okul {

template<class T>
class Agac {
    struct Dugum {
        explicit Dugum(T veri) : deger(std::move(veri)) {}

        T deger;
        std::unique_ptr<Dugum> sol, sag;
    };

    std::unique_ptr<Dugum> kok_;

    template<class Islem>
    static void gez(const Dugum* d, const Islem& islem) {
        if (!d) {
            return;
        }

        gez(d->sol.get(), islem);
        islem(d->deger);
        gez(d->sag.get(), islem);
    }

public:
    void ekle(T veri) {
        auto* yer = &kok_;

        while (*yer) {
            if (veri < (*yer)->deger) {
                yer = &(*yer)->sol;
            } else {
                yer = &(*yer)->sag;
            }
        }

        *yer = std::make_unique<Dugum>(std::move(veri));
    }

    template<class Islem>
    void icSira(const Islem& islem) const {
        gez(kok_.get(), islem);
    }
};

}

#endif

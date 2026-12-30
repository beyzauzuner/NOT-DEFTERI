#ifndef OKUL_LISTE_HPP
#define OKUL_LISTE_HPP

#include <memory>
#include <type_traits>
#include <utility>

namespace okul {

template<class T>
class Liste {
    struct Dugum {
        explicit Dugum(T veri) : deger(std::move(veri)) {}

        T deger;
        std::unique_ptr<Dugum> sonraki;
    };

    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;

public:
    template<bool Sabit>
    class Yineleyici {
        using Konum = std::conditional_t<Sabit, const Dugum*, Dugum*>;
        Konum simdi_;

    public:
        explicit Yineleyici(Konum d) : simdi_(d) {}

        using Referans = std::conditional_t<Sabit, const T&, T&>;

        Referans operator*() const {
            return simdi_->deger;
        }

        Yineleyici& operator++() {
            simdi_ = simdi_->sonraki.get();
            return *this;
        }

        bool operator!=(const Yineleyici& it) const {
            return simdi_ != it.simdi_;
        }

        bool operator==(const Yineleyici& it) const {
            return simdi_ == it.simdi_;
        }
    };

    using iterator = Yineleyici<false>;
    using const_iterator = Yineleyici<true>;

    Liste() = default;

    Liste(Liste&& diger) noexcept
        : bas_(std::move(diger.bas_)),
          son_(std::exchange(diger.son_, nullptr)) {}

    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = std::exchange(diger.son_, nullptr);
        }

        return *this;
    }

    ~Liste() {
        temizle();
    }

    T& ekleSona(T veri) {
        auto yeni = std::make_unique<Dugum>(std::move(veri));
        auto* adres = yeni.get();

        if (son_) {
            son_->sonraki = std::move(yeni);
        } else {
            bas_ = std::move(yeni);
        }

        son_ = adres;
        return son_->deger;
    }

    bool bosMu() const {
        return !bas_;
    }

    iterator begin() {
        return iterator(bas_.get());
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(bas_.get());
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

private:
    void temizle() noexcept {
        while (bas_) {
            auto eski = std::move(bas_);
            bas_ = std::move(eski->sonraki);
        }

        son_ = nullptr;
    }
};

}

#endif

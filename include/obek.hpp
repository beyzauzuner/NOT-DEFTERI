#ifndef OBEK_HPP
#define OBEK_HPP

#include <vector>
#include <stdexcept>
#include <utility>
#include <cstddef>

namespace okul {

    template <typename T>
    class Obek {
    public:
        bool bosMu() const {
            return veri_.empty();
        }
        void ekle(T eleman) {
        veri_.push_back(std::move(eleman));
        auto i = veri_.size() - 1;
        while (i > 0) {
            const auto ust = (i - 1) / 2;
            if (!(veri_[ust] < veri_[i])) break;
            std::swap(veri_[ust], veri_[i]);
            i = ust;
        }
    }

    T enBuyuguAl() {
        if (bosMu()) throw std::out_of_range("obek bos.");
        T sonuc = std::move(veri_.front());
        if (veri_.size() == 1) {
            veri_.pop_back();
            return sonuc;
        }
        veri_.front() = std::move(veri_.back());
        veri_.pop_back();
        std::size_t i = 0;
        while (2*i + 1 < veri_.size()) {
            auto buyuk = 2*i + 1;
            if (buyuk + 1 < veri_.size() && veri_[buyuk] < veri_[buyuk + 1]) ++buyuk;
            if (!(veri_[i] < veri_[buyuk])) break;
            std::swap(veri_[i], veri_[buyuk]);
            i = buyuk;
        }
        return sonuc;
    }

    private:
        std::vector<T> veri_;
    };

}

#endif


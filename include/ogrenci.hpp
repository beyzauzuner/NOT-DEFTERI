#ifndef OKUL_OGRENCI_HPP
#define OKUL_OGRENCI_HPP
#include <compare>
#include <iosfwd>
#include <string>

namespace okul {
class Ogrenci {
public:
    Ogrenci(std::string no, std::string ad, std::string soyad);
    const std::string& no() const;
    const std::string& ad() const;
    const std::string& soyad() const;
    static bool gecerliMi(const std::string& no, const std::string& ad,
                          const std::string& soyad);
    bool gecerliMi() const;
    bool operator==(const Ogrenci& diger) const;
    std::strong_ordering operator<=>(const Ogrenci& diger) const;
    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);
private:
    std::string no_, ad_, soyad_;
};
}
#endif

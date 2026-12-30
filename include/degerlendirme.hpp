#ifndef OKUL_DEGERLENDIRME_HPP
#define OKUL_DEGERLENDIRME_HPP

#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    virtual std::string ayrinti() const;

    const std::string& ad() const;
    double agirlik() const;

protected:
    static double dogrula(double puan);

private:
    std::string ad_;
    double agirlik_;
};

}

#endif

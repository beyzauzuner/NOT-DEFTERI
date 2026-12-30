#ifndef OKUL_NOTLAR_HPP
#define OKUL_NOTLAR_HPP

#include <string>
#include <vector>

namespace okul {

std::string harfNotu(double ortalama);
double katsayi(double ortalama);
const std::vector<std::string>& harfler();
bool kaldiMi(double ortalama);

}

#endif

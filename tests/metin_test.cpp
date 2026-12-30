#include "kontrol.hpp"
#include "metin.hpp"

int main() {
    KONTROL(okul::kirp("  Ayse Yilmaz \t") == "Ayse Yilmaz");
    KONTROL(okul::kirp("  \t").empty());
}

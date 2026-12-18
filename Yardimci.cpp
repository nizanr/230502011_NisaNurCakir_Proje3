#include "Yardimci.h"
#include <iostream>
#include <sstream>
#include <cstdlib>

std::string metinOku(const std::string& mesaj) {
    std::cout << mesaj;
    std::string satir;
    if (!std::getline(std::cin, satir)) {
        std::cout << std::endl << "Giriş sonlandı. Program kapatılıyor." << std::endl;
        std::exit(0);
    }
    // baştaki/sondaki boşlukları ve \r karakterini temizle
    size_t bas = satir.find_first_not_of(" \t\r");
    size_t son = satir.find_last_not_of(" \t\r");
    if (bas == std::string::npos) return "";
    return satir.substr(bas, son - bas + 1);
}

int tamSayiOku(const std::string& mesaj) {
    while (true) {
        std::string s = metinOku(mesaj);
        std::istringstream iss(s);
        int deger;
        char fazla;
        if (iss >> deger && !(iss >> fazla))
            return deger;
        std::cout << "Uyarı: Lütfen geçerli bir tam sayı giriniz." << std::endl;
    }
}

double ondalikOku(const std::string& mesaj) {
    while (true) {
        std::string s = metinOku(mesaj);
        for (char& c : s)
            if (c == ',') c = '.';   // 12,5 yazımını da kabul et
        std::istringstream iss(s);
        double deger;
        char fazla;
        if (iss >> deger && !(iss >> fazla))
            return deger;
        std::cout << "Uyarı: Lütfen geçerli bir sayı giriniz." << std::endl;
    }
}

bool sadeceRakamMi(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

std::string solaHizala(const std::string& metin, size_t genislik) {
    size_t karakterSayisi = 0;
    for (unsigned char c : metin)
        if ((c & 0xC0) != 0x80) ++karakterSayisi;   // UTF-8 devam baytlarını sayma
    if (karakterSayisi >= genislik) return metin;
    return metin + std::string(genislik - karakterSayisi, ' ');
}

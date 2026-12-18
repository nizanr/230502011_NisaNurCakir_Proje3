#ifndef YARDIMCI_H
#define YARDIMCI_H

#include <string>

// Konsoldan güvenli veri okuma yardımcıları
std::string metinOku(const std::string& mesaj);
int tamSayiOku(const std::string& mesaj);
double ondalikOku(const std::string& mesaj);
bool sadeceRakamMi(const std::string& s);
// Türkçe (UTF-8) karakterleri doğru sayarak metni sağdan boşlukla doldurur
std::string solaHizala(const std::string& metin, size_t genislik);

#endif

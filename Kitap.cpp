#include "Kitap.h"

const double Kitap::INDIRIM_ORANI = 0.05;   // %5

Kitap::Kitap(int urunNo, const std::string& urunAdi, double birimFiyat,
             int stokMiktari, const std::string& yazar)
    : Urun(urunNo, urunAdi, birimFiyat, stokMiktari), yazar(yazar) {}

Kitap::~Kitap() {}

std::string Kitap::getYazar() const { return yazar; }

double Kitap::fiyatHesapla() const {
    return getBirimFiyat() * (1.0 - INDIRIM_ORANI);
}

double Kitap::getIndirimOrani() const { return INDIRIM_ORANI; }
std::string Kitap::getTurAdi() const { return "Kitap"; }
std::string Kitap::ekBilgi() const { return "Yazar: " + yazar; }

#include "GiyimUrunu.h"

const double GiyimUrunu::INDIRIM_ORANI = 0.20;   // %20

GiyimUrunu::GiyimUrunu(int urunNo, const std::string& urunAdi, double birimFiyat,
                       int stokMiktari, const std::string& beden)
    : Urun(urunNo, urunAdi, birimFiyat, stokMiktari), beden(beden) {}

GiyimUrunu::~GiyimUrunu() {}

std::string GiyimUrunu::getBeden() const { return beden; }

double GiyimUrunu::fiyatHesapla() const {
    return getBirimFiyat() * (1.0 - INDIRIM_ORANI);
}

double GiyimUrunu::getIndirimOrani() const { return INDIRIM_ORANI; }
std::string GiyimUrunu::getTurAdi() const { return "Giyim"; }
std::string GiyimUrunu::ekBilgi() const { return "Beden: " + beden; }

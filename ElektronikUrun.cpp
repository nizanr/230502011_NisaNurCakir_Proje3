#include "ElektronikUrun.h"
#include <stdexcept>

const double ElektronikUrun::INDIRIM_ORANI = 0.10;   // %10

ElektronikUrun::ElektronikUrun(int urunNo, const std::string& urunAdi, double birimFiyat,
                               int stokMiktari, int garantiSuresi)
    : Urun(urunNo, urunAdi, birimFiyat, stokMiktari), garantiSuresi(garantiSuresi) {
    if (garantiSuresi < 0)
        throw std::invalid_argument("Garanti süresi negatif olamaz.");
}

ElektronikUrun::~ElektronikUrun() {}

int ElektronikUrun::getGarantiSuresi() const { return garantiSuresi; }

// İndirimli fiyat = birim fiyat * (1 - indirim oranı)
double ElektronikUrun::fiyatHesapla() const {
    return getBirimFiyat() * (1.0 - INDIRIM_ORANI);
}

double ElektronikUrun::getIndirimOrani() const { return INDIRIM_ORANI; }
std::string ElektronikUrun::getTurAdi() const { return "Elektronik"; }
std::string ElektronikUrun::ekBilgi() const {
    return "Garanti: " + std::to_string(garantiSuresi) + " ay";
}

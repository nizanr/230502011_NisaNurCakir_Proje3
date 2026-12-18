#include "KapidaOdeme.h"
#include <iostream>
#include <iomanip>

const double KapidaOdeme::HIZMET_BEDELI = 50.0;

KapidaOdeme::KapidaOdeme() {}
KapidaOdeme::~KapidaOdeme() {}

// Kural: sepet tutarına 50 TL hizmet bedeli eklenir
double KapidaOdeme::odenecekTutar(double sepetTutari) const {
    return sepetTutari + HIZMET_BEDELI;
}

bool KapidaOdeme::odemeYap(double tutar) {
    if (tutar <= 0) {
        std::cout << "Uyarı: Geçersiz ödeme tutarı." << std::endl;
        return false;
    }
    odenenTutar = tutar;
    std::cout << std::fixed << std::setprecision(2)
              << ">> Kapıda ödeme seçildi. Teslimatta " << tutar
              << " TL tahsil edilecektir (" << HIZMET_BEDELI
              << " TL hizmet bedeli dahil)." << std::endl;
    return true;
}

std::string KapidaOdeme::getYontemAdi() const { return "Kapıda Ödeme"; }
double KapidaOdeme::getHizmetBedeli() { return HIZMET_BEDELI; }

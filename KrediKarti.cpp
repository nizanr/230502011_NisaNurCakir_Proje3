#include "KrediKarti.h"
#include "Yardimci.h"
#include <iostream>
#include <iomanip>

KrediKarti::KrediKarti(const std::string& kartSahibi, const std::string& kartNumarasi,
                       const std::string& cvv)
    : kartSahibi(kartSahibi), kartNumarasi(kartNumarasi), cvv(cvv) {}

KrediKarti::~KrediKarti() {}

std::string KrediKarti::maskeliKartNo() const {
    if (kartNumarasi.size() < 4) return "****";
    return "**** **** **** " + kartNumarasi.substr(kartNumarasi.size() - 4);
}

// Kural: kart numarası 16 rakam, CVV 3 rakam, kart sahibi boş olamaz
bool KrediKarti::odemeYap(double tutar) {
    if (tutar <= 0) {
        std::cout << "Uyarı: Geçersiz ödeme tutarı." << std::endl;
        return false;
    }
    if (kartSahibi.empty()) {
        std::cout << "Uyarı: Kart sahibi adı boş olamaz." << std::endl;
        return false;
    }
    if (kartNumarasi.size() != 16 || !sadeceRakamMi(kartNumarasi)) {
        std::cout << "Uyarı: Kart numarası 16 haneli olmalı ve yalnızca rakam içermelidir." << std::endl;
        return false;
    }
    if (cvv.size() != 3 || !sadeceRakamMi(cvv)) {
        std::cout << "Uyarı: CVV 3 haneli bir sayı olmalıdır." << std::endl;
        return false;
    }
    odenenTutar = tutar;
    std::cout << std::fixed << std::setprecision(2)
              << ">> Kredi kartı ile " << tutar << " TL ödeme onaylandı ("
              << maskeliKartNo() << ")." << std::endl;
    return true;
}

std::string KrediKarti::getYontemAdi() const { return "Kredi Kartı"; }

void KrediKarti::faturaOlustur() const {
    std::cout << std::fixed << std::setprecision(2)
              << "=========== FATURA ===========" << std::endl
              << "Ödeme yöntemi : " << getYontemAdi() << std::endl
              << "Kart          : " << maskeliKartNo() << std::endl
              << "Kart sahibi   : " << kartSahibi << std::endl
              << "Toplam tutar  : " << odenenTutar << " TL" << std::endl
              << "==============================" << std::endl;
}

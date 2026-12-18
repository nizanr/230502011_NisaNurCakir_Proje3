#include "Havale.h"
#include "Yardimci.h"
#include <iostream>
#include <iomanip>

Havale::Havale(const std::string& gonderenAdi, const std::string& iban)
    : gonderenAdi(gonderenAdi), iban(iban) {}

Havale::~Havale() {}

// Kural: IBAN "TR" ile başlamalı ve toplam 26 karakter olmalı (TR + 24 rakam)
bool Havale::odemeYap(double tutar) {
    if (tutar <= 0) {
        std::cout << "Uyarı: Geçersiz ödeme tutarı." << std::endl;
        return false;
    }
    if (gonderenAdi.empty()) {
        std::cout << "Uyarı: Gönderen adı boş olamaz." << std::endl;
        return false;
    }
    if (iban.size() != 26 || iban.substr(0, 2) != "TR" || !sadeceRakamMi(iban.substr(2))) {
        std::cout << "Uyarı: IBAN 'TR' ile başlamalı ve ardından 24 rakam gelmelidir." << std::endl;
        return false;
    }
    odenenTutar = tutar;
    std::cout << std::fixed << std::setprecision(2)
              << ">> " << iban << " hesabından " << tutar
              << " TL havale alındı." << std::endl;
    return true;
}

std::string Havale::getYontemAdi() const { return "Havale/EFT"; }

void Havale::faturaOlustur() const {
    std::cout << std::fixed << std::setprecision(2)
              << "=========== FATURA ===========" << std::endl
              << "Ödeme yöntemi : " << getYontemAdi() << std::endl
              << "Gönderen      : " << gonderenAdi << std::endl
              << "IBAN          : " << iban << std::endl
              << "Toplam tutar  : " << odenenTutar << " TL" << std::endl
              << "==============================" << std::endl;
}

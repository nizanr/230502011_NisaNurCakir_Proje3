#include "Urun.h"
#include "Yardimci.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

Urun::Urun(int urunNo, const std::string& urunAdi, double birimFiyat, int stokMiktari)
    : urunNo(urunNo), urunAdi(urunAdi), birimFiyat(0), stokMiktari(0) {
    if (urunNo <= 0)
        throw std::invalid_argument("Ürün numarası pozitif olmalıdır.");
    setBirimFiyat(birimFiyat);
    setStokMiktari(stokMiktari);
}

Urun::~Urun() {}

int Urun::getUrunNo() const { return urunNo; }
std::string Urun::getUrunAdi() const { return urunAdi; }
double Urun::getBirimFiyat() const { return birimFiyat; }
int Urun::getStokMiktari() const { return stokMiktari; }

void Urun::setBirimFiyat(double yeniFiyat) {
    if (yeniFiyat <= 0)
        throw std::invalid_argument("Ürün fiyatı pozitif olmalıdır.");
    birimFiyat = yeniFiyat;
}

void Urun::setStokMiktari(int yeniStok) {
    if (yeniStok < 0)
        throw std::invalid_argument("Stok miktarı negatif olamaz.");
    stokMiktari = yeniStok;
}

void Urun::stokAzalt(int adet) {
    if (adet <= 0 || adet > stokMiktari)
        throw std::runtime_error("Yetersiz stok: " + urunAdi);
    stokMiktari -= adet;
}

void Urun::bilgiYazdir() const {
    std::cout << std::fixed << std::setprecision(2)
              << "No: " << std::setw(4) << urunNo
              << " | " << solaHizala(getTurAdi(), 10)
              << " | " << solaHizala(urunAdi, 22)
              << " | Fiyat: " << std::setw(9) << birimFiyat << " TL"
              << " | İndirimli: " << std::setw(9) << fiyatHesapla() << " TL"
              << " (%" << static_cast<int>(getIndirimOrani() * 100 + 0.5) << ")"
              << " | Stok: " << std::setw(3) << stokMiktari
              << " | " << ekBilgi() << std::endl;
}

#include "Siparis.h"
#include <iostream>
#include <iomanip>

int Siparis::sonSiparisNo = 1000;
int Siparis::toplamSiparisSayisi = 0;
double Siparis::toplamTahsilat = 0.0;

Siparis::Siparis(const std::string& musteriAdi, const AlisverisSepeti& sepet,
                 double toplamOdemeTutari, const std::string& odemeYontemi)
    : siparisNo(++sonSiparisNo), musteriAdi(musteriAdi),
      toplamOdemeTutari(toplamOdemeTutari), odemeYontemi(odemeYontemi) {
    // Sepetteki ürünlerin o anki bilgileri kopyalanır
    for (const SepetKalemi& k : sepet.getKalemler()) {
        Urun* u = k.getUrun();
        urunler.push_back({u->getUrunNo(), u->getUrunAdi(), u->getTurAdi(),
                           k.getAdet(), u->fiyatHesapla(), k.araToplam()});
    }
    ++toplamSiparisSayisi;
    toplamTahsilat += toplamOdemeTutari;
}

Siparis::~Siparis() {}

int Siparis::getSiparisNo() const { return siparisNo; }
std::string Siparis::getMusteriAdi() const { return musteriAdi; }
double Siparis::getToplamOdemeTutari() const { return toplamOdemeTutari; }
std::string Siparis::getOdemeYontemi() const { return odemeYontemi; }

void Siparis::bilgiYazdir() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Sipariş No: " << siparisNo << " | Müşteri: " << musteriAdi
              << " | Ödeme: " << odemeYontemi << std::endl;
    for (const SiparisKalemi& k : urunler) {
        std::cout << "   - [" << k.urunNo << "] " << k.urunAdi << " (" << k.turAdi << ") x"
                  << k.adet << " @ " << k.indirimliBirimFiyat << " TL = "
                  << k.araToplam << " TL" << std::endl;
    }
    std::cout << "   Toplam ödeme: " << toplamOdemeTutari << " TL" << std::endl;
}

int Siparis::getToplamSiparisSayisi() { return toplamSiparisSayisi; }
double Siparis::getToplamTahsilat() { return toplamTahsilat; }

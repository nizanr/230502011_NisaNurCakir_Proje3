#ifndef SIPARIS_H
#define SIPARIS_H

#include <string>
#include <vector>
#include "AlisverisSepeti.h"

// Siparişteki ürünün sipariş anındaki kopyası.
// Ürün fiyatı sonradan değişse bile sipariş bilgisi korunur.
struct SiparisKalemi {
    int urunNo;
    std::string urunAdi;
    std::string turAdi;
    int adet;
    double indirimliBirimFiyat;
    double araToplam;
};

class Siparis {
private:
    int siparisNo;
    std::string musteriAdi;
    std::vector<SiparisKalemi> urunler;
    double toplamOdemeTutari;
    std::string odemeYontemi;

    static int sonSiparisNo;            // benzersiz numara üretmek için
    static int toplamSiparisSayisi;     // başarılı sipariş sayısı
    static double toplamTahsilat;       // başarılı siparişlerin toplam tutarı

public:
    // Yalnızca ödeme başarılı olduğunda oluşturulur
    Siparis(const std::string& musteriAdi, const AlisverisSepeti& sepet,
            double toplamOdemeTutari, const std::string& odemeYontemi);
    ~Siparis();

    int getSiparisNo() const;
    std::string getMusteriAdi() const;
    double getToplamOdemeTutari() const;
    std::string getOdemeYontemi() const;
    void bilgiYazdir() const;

    // Statik üye fonksiyonlar
    static int getToplamSiparisSayisi();
    static double getToplamTahsilat();
};

#endif

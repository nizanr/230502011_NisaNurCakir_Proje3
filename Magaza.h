#ifndef MAGAZA_H
#define MAGAZA_H

#include <vector>
#include "Urun.h"
#include "AlisverisSepeti.h"
#include "Siparis.h"
#include "Odeme.h"

// Sistemi yöneten sınıf: ürünlerin sahibidir (new ile oluşturur, yıkıcıda siler).
// Sepet ve siparişler bileşim ile Magaza'nın içinde tutulur.
class Magaza {
private:
    std::vector<Urun*> urunler;          // temel sınıf işaretçileri (çok biçimlilik)
    AlisverisSepeti sepet;
    std::vector<Siparis> siparisler;

    Urun* urunBul(int urunNo) const;
    Odeme* odemeYontemiSec(double sepetTutari);   // new ile oluşturur, çağıran siler

public:
    Magaza();
    ~Magaza();

    // Kopyalama kapatıldı: ürün işaretçilerinin iki kez silinmesini önler
    Magaza(const Magaza&) = delete;
    Magaza& operator=(const Magaza&) = delete;

    void ornekUrunleriYukle();

    void urunEkle();
    void urunleriListele() const;
    void urunAra() const;
    void sepeteEkle();
    void sepettenCikar();
    void sepetiGoruntule() const;
    void sepetToplaminiGoster() const;
    void siparisOlustur();
    void siparisleriListele() const;
    void toplamSiparisSayisiniGoster() const;
    void toplamTahsilatiGoster() const;
    void urunFiyatiGuncelle();
};

#endif

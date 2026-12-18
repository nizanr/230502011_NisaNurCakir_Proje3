#ifndef SEPETKALEMI_H
#define SEPETKALEMI_H

#include "Urun.h"

// Sepetteki tek bir satır: ürüne işaretçi + adet.
// Ürün nesnesinin sahibi Magaza sınıfıdır; SepetKalemi ürünü silmez.
class SepetKalemi {
private:
    Urun* urun;
    int adet;

public:
    SepetKalemi(Urun* urun, int adet);
    ~SepetKalemi();

    Urun* getUrun() const;
    int getAdet() const;
    void adetArtir(int miktar);

    double araToplam() const;   // indirimli fiyat * adet
};

#endif

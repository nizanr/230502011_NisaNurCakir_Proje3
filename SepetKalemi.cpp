#include "SepetKalemi.h"
#include <stdexcept>

SepetKalemi::SepetKalemi(Urun* urun, int adet) : urun(urun), adet(adet) {
    if (urun == nullptr)
        throw std::invalid_argument("Geçersiz ürün.");
    if (adet <= 0)
        throw std::invalid_argument("Ürün adedi pozitif bir tam sayı olmalıdır.");
}

SepetKalemi::~SepetKalemi() {}   // ürün burada silinmez (sahibi Magaza)

Urun* SepetKalemi::getUrun() const { return urun; }
int SepetKalemi::getAdet() const { return adet; }

void SepetKalemi::adetArtir(int miktar) {
    if (miktar <= 0)
        throw std::invalid_argument("Ürün adedi pozitif bir tam sayı olmalıdır.");
    adet += miktar;
}

double SepetKalemi::araToplam() const {
    return urun->fiyatHesapla() * adet;
}

#ifndef KITAP_H
#define KITAP_H

#include "Urun.h"

class Kitap : public Urun {
private:
    std::string yazar;
    static const double INDIRIM_ORANI;

public:
    Kitap(int urunNo, const std::string& urunAdi, double birimFiyat,
          int stokMiktari, const std::string& yazar);
    ~Kitap() override;

    std::string getYazar() const;

    double fiyatHesapla() const override;
    double getIndirimOrani() const override;
    std::string getTurAdi() const override;
    std::string ekBilgi() const override;
};

#endif

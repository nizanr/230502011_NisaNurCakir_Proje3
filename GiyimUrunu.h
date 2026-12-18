#ifndef GIYIMURUNU_H
#define GIYIMURUNU_H

#include "Urun.h"

class GiyimUrunu : public Urun {
private:
    std::string beden;
    static const double INDIRIM_ORANI;

public:
    GiyimUrunu(int urunNo, const std::string& urunAdi, double birimFiyat,
               int stokMiktari, const std::string& beden);
    ~GiyimUrunu() override;

    std::string getBeden() const;

    double fiyatHesapla() const override;
    double getIndirimOrani() const override;
    std::string getTurAdi() const override;
    std::string ekBilgi() const override;
};

#endif

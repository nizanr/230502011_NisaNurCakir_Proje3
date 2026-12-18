#ifndef ELEKTRONIKURUN_H
#define ELEKTRONIKURUN_H

#include "Urun.h"

class ElektronikUrun : public Urun {
private:
    int garantiSuresi;   // ay cinsinden
    static const double INDIRIM_ORANI;

public:
    ElektronikUrun(int urunNo, const std::string& urunAdi, double birimFiyat,
                   int stokMiktari, int garantiSuresi);
    ~ElektronikUrun() override;

    int getGarantiSuresi() const;

    double fiyatHesapla() const override;
    double getIndirimOrani() const override;
    std::string getTurAdi() const override;
    std::string ekBilgi() const override;
};

#endif

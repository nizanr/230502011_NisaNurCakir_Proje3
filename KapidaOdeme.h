#ifndef KAPIDAODEME_H
#define KAPIDAODEME_H

#include "Odeme.h"

// Yalnızca Odeme'den türer (Faturalandirilabilir değildir)
class KapidaOdeme : public Odeme {
private:
    static const double HIZMET_BEDELI;   // 50 TL

public:
    KapidaOdeme();
    ~KapidaOdeme() override;

    double odenecekTutar(double sepetTutari) const override;   // + 50 TL
    bool odemeYap(double tutar) override;
    std::string getYontemAdi() const override;
    static double getHizmetBedeli();
};

#endif

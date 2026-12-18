#ifndef HAVALE_H
#define HAVALE_H

#include "Odeme.h"
#include "Faturalandirilabilir.h"

// Çoklu kalıtım: hem Odeme hem Faturalandirilabilir
class Havale : public Odeme, public Faturalandirilabilir {
private:
    std::string gonderenAdi;
    std::string iban;   // TR + 24 rakam

public:
    Havale(const std::string& gonderenAdi, const std::string& iban);
    ~Havale() override;

    bool odemeYap(double tutar) override;
    std::string getYontemAdi() const override;
    void faturaOlustur() const override;
};

#endif

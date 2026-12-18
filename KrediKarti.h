#ifndef KREDIKARTI_H
#define KREDIKARTI_H

#include "Odeme.h"
#include "Faturalandirilabilir.h"

// Çoklu kalıtım: hem Odeme hem Faturalandirilabilir
class KrediKarti : public Odeme, public Faturalandirilabilir {
private:
    std::string kartSahibi;
    std::string kartNumarasi;   // 16 haneli
    std::string cvv;            // 3 haneli

    std::string maskeliKartNo() const;

public:
    KrediKarti(const std::string& kartSahibi, const std::string& kartNumarasi,
               const std::string& cvv);
    ~KrediKarti() override;

    bool odemeYap(double tutar) override;
    std::string getYontemAdi() const override;
    void faturaOlustur() const override;
};

#endif

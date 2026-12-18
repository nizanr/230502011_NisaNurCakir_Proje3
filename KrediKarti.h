#ifndef KREDIKARTI_H
#define KREDIKARTI_H

#include "Odeme.h"
#include "Faturalandirilebilir.h"

// Çoklu kalıtım: hem Odeme hem Faturalandirilebilir
class KrediKarti : public Odeme, public Faturalandirilebilir {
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

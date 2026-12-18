#ifndef ODEME_H
#define ODEME_H

#include <string>

// Soyut ödeme sınıfı. Ödeme yöntemleri Odeme* (temel sınıf işaretçisi)
// üzerinden çok biçimli olarak kullanılır.
class Odeme {
protected:
    double odenenTutar;   // başarılı ödemede tahsil edilen tutar

public:
    Odeme();
    virtual ~Odeme();   // soyut temel sınıfta sanal yıkıcı

    // Saf sanal: her yöntem kendi kuralına göre ödeme yapar, başarılıysa true döner
    virtual bool odemeYap(double tutar) = 0;
    virtual std::string getYontemAdi() const = 0;

    // Sepet tutarından ödenecek tutarı hesaplar (varsayılan: aynen)
    virtual double odenecekTutar(double sepetTutari) const;

    double getOdenenTutar() const;
};

#endif

#ifndef FATURALANDIRILABILIR_H
#define FATURALANDIRILABILIR_H

// Arayüz niteliğinde soyut sınıf: veri üyesi yok, yalnızca saf sanal fonksiyon.
class Faturalandirilabilir {
public:
    virtual ~Faturalandirilabilir() {}
    virtual void faturaOlustur() const = 0;
};

#endif

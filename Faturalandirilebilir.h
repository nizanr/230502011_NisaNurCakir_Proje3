#ifndef FATURALANDIRILEBILIR_H
#define FATURALANDIRILEBILIR_H

// Arayüz niteliğinde soyut sınıf: veri üyesi yok, yalnızca saf sanal fonksiyon.
class Faturalandirilebilir {
public:
    virtual ~Faturalandirilebilir() {}
    virtual void faturaOlustur() const = 0;
};

#endif

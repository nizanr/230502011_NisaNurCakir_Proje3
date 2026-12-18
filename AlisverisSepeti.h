#ifndef ALISVERISSEPETI_H
#define ALISVERISSEPETI_H

#include <vector>
#include <ostream>
#include "SepetKalemi.h"

// Bileşim (composition): SepetKalemi nesneleri sepetin içinde değer olarak
// saklanır; sepet yok olduğunda kalemler de yok olur.
class AlisverisSepeti {
private:
    std::vector<SepetKalemi> kalemler;

    int kalemBul(int urunNo) const;   // bulunamazsa -1

public:
    AlisverisSepeti();
    ~AlisverisSepeti();

    // + : sepete kalem ekler (aynı ürün varsa adedi artırır)
    AlisverisSepeti& operator+(const SepetKalemi& kalem);
    // - : ürün numarasına göre kalemi sepetten çıkarır
    AlisverisSepeti& operator-(int urunNo);
    // << : sepet içeriğini yazdırır (friend, private kalemlere erişir)
    friend std::ostream& operator<<(std::ostream& os, const AlisverisSepeti& sepet);

    double toplamTutar() const;
    bool bosMu() const;
    void temizle();
    int sepettekiAdet(int urunNo) const;
    const std::vector<SepetKalemi>& getKalemler() const;
};

#endif

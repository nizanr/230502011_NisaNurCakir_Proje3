#include "AlisverisSepeti.h"
#include "Yardimci.h"
#include <iomanip>
#include <stdexcept>

AlisverisSepeti::AlisverisSepeti() {}
AlisverisSepeti::~AlisverisSepeti() {}

int AlisverisSepeti::kalemBul(int urunNo) const {
    for (size_t i = 0; i < kalemler.size(); ++i)
        if (kalemler[i].getUrun()->getUrunNo() == urunNo)
            return static_cast<int>(i);
    return -1;
}

AlisverisSepeti& AlisverisSepeti::operator+(const SepetKalemi& kalem) {
    Urun* urun = kalem.getUrun();
    int mevcut = sepettekiAdet(urun->getUrunNo());

    // Stoktan fazla ürün sepete eklenemez (sepetteki adet de hesaba katılır)
    if (mevcut + kalem.getAdet() > urun->getStokMiktari())
        throw std::runtime_error("Stok yetersiz! " + urun->getUrunAdi() +
                                 " için stok: " + std::to_string(urun->getStokMiktari()) +
                                 ", sepette: " + std::to_string(mevcut));

    int indeks = kalemBul(urun->getUrunNo());
    if (indeks != -1)
        kalemler[indeks].adetArtir(kalem.getAdet());   // aynı ürün: adet artır
    else
        kalemler.push_back(kalem);                     // yeni kalem
    return *this;
}

AlisverisSepeti& AlisverisSepeti::operator-(int urunNo) {
    int indeks = kalemBul(urunNo);
    if (indeks == -1)
        throw std::runtime_error("Sepette " + std::to_string(urunNo) +
                                 " numaralı ürün bulunmamaktadır.");
    kalemler.erase(kalemler.begin() + indeks);
    return *this;
}

std::ostream& operator<<(std::ostream& os, const AlisverisSepeti& sepet) {
    if (sepet.kalemler.empty()) {
        os << "Alışveriş sepeti boş." << std::endl;
        return os;
    }
    os << std::fixed << std::setprecision(2);
    os << "---------------------- ALIŞVERİŞ SEPETİ ----------------------" << std::endl;
    for (const SepetKalemi& k : sepet.kalemler) {
        Urun* u = k.getUrun();
        os << "[" << u->getUrunNo() << "] " << solaHizala(u->getUrunAdi(), 22) << " (" << u->getTurAdi() << ", " << u->ekBilgi() << ")" << std::endl
           << "      Adet: " << k.getAdet()
           << " | Birim: " << u->getBirimFiyat() << " TL"
           << " | İndirimli birim: " << u->fiyatHesapla() << " TL"
           << " | Ara toplam: " << k.araToplam() << " TL" << std::endl;
    }
    os << "---------------------------------------------------------------" << std::endl;
    os << "SEPET TOPLAMI: " << sepet.toplamTutar() << " TL" << std::endl;
    return os;
}

double AlisverisSepeti::toplamTutar() const {
    double toplam = 0;
    for (const SepetKalemi& k : kalemler)
        toplam += k.araToplam();
    return toplam;
}

bool AlisverisSepeti::bosMu() const { return kalemler.empty(); }
void AlisverisSepeti::temizle() { kalemler.clear(); }

int AlisverisSepeti::sepettekiAdet(int urunNo) const {
    int indeks = kalemBul(urunNo);
    return indeks == -1 ? 0 : kalemler[indeks].getAdet();
}

const std::vector<SepetKalemi>& AlisverisSepeti::getKalemler() const { return kalemler; }

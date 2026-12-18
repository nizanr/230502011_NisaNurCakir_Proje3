#include "Magaza.h"
#include "ElektronikUrun.h"
#include "GiyimUrunu.h"
#include "Kitap.h"
#include "KrediKarti.h"
#include "Havale.h"
#include "KapidaOdeme.h"
#include "Faturalandirilabilir.h"
#include "Yardimci.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

Magaza::Magaza() {}

Magaza::~Magaza() {
    for (Urun* u : urunler)
        delete u;   // sanal yıkıcı sayesinde doğru alt sınıf yıkıcısı çağrılır
    urunler.clear();
}

Urun* Magaza::urunBul(int urunNo) const {
    for (Urun* u : urunler)
        if (u->getUrunNo() == urunNo)
            return u;
    return nullptr;
}

void Magaza::ornekUrunleriYukle() {
    urunler.push_back(new ElektronikUrun(101, "Kablosuz Kulaklık", 1500.0, 10, 24));
    urunler.push_back(new ElektronikUrun(102, "Akıllı Saat", 3200.0, 5, 12));
    urunler.push_back(new GiyimUrunu(201, "Kot Ceket", 900.0, 8, "M"));
    urunler.push_back(new Kitap(301, "Sefiller", 250.0, 20, "Victor Hugo"));
}

void Magaza::urunEkle() {
    std::cout << "\n--- YENİ ÜRÜN EKLEME ---" << std::endl
              << "1. Elektronik Ürün\n2. Giyim Ürünü\n3. Kitap" << std::endl;
    int tur = tamSayiOku("Ürün türü: ");
    if (tur < 1 || tur > 3) {
        std::cout << "Uyarı: Geçersiz ürün türü." << std::endl;
        return;
    }

    int no = tamSayiOku("Ürün numarası: ");
    if (no <= 0) {
        std::cout << "Uyarı: Ürün numarası pozitif olmalıdır." << std::endl;
        return;
    }
    if (urunBul(no) != nullptr) {
        std::cout << "Uyarı: " << no << " numaralı ürün sistemde zaten kayıtlı!" << std::endl;
        return;
    }

    std::string ad = metinOku("Ürün adı: ");
    if (ad.empty()) {
        std::cout << "Uyarı: Ürün adı boş olamaz." << std::endl;
        return;
    }
    double fiyat = ondalikOku("Birim fiyat (TL): ");
    if (fiyat <= 0) {
        std::cout << "Uyarı: Ürün fiyatı pozitif olmalıdır." << std::endl;
        return;
    }
    int stok = tamSayiOku("Stok miktarı: ");
    if (stok < 0) {
        std::cout << "Uyarı: Stok miktarı negatif olamaz." << std::endl;
        return;
    }

    try {
        Urun* yeni = nullptr;
        if (tur == 1) {
            int garanti = tamSayiOku("Garanti süresi (ay): ");
            yeni = new ElektronikUrun(no, ad, fiyat, stok, garanti);
        } else if (tur == 2) {
            std::string beden = metinOku("Beden: ");
            yeni = new GiyimUrunu(no, ad, fiyat, stok, beden);
        } else {
            std::string yazar = metinOku("Yazar: ");
            yeni = new Kitap(no, ad, fiyat, stok, yazar);
        }
        urunler.push_back(yeni);
        std::cout << "Ürün başarıyla eklendi." << std::endl;
    } catch (const std::exception& e) {
        // Yapıcı istisna fırlatırsa nesne oluşmaz, bellek sızıntısı olmaz
        std::cout << "Uyarı: " << e.what() << std::endl;
    }
}

void Magaza::urunleriListele() const {
    std::cout << "\n--- KAYITLI ÜRÜNLER ---" << std::endl;
    if (urunler.empty()) {
        std::cout << "Sistemde kayıtlı ürün yok." << std::endl;
        return;
    }
    for (const Urun* u : urunler)
        u->bilgiYazdir();   // çok biçimli çağrılar (fiyatHesapla, ekBilgi...)
}

void Magaza::urunAra() const {
    int no = tamSayiOku("Aranacak ürün numarası: ");
    Urun* u = urunBul(no);
    if (u == nullptr)
        std::cout << "Uyarı: " << no << " numaralı ürün bulunamadı." << std::endl;
    else
        u->bilgiYazdir();
}

void Magaza::sepeteEkle() {
    int no = tamSayiOku("Sepete eklenecek ürün numarası: ");
    Urun* u = urunBul(no);
    if (u == nullptr) {
        std::cout << "Uyarı: " << no << " numaralı ürün bulunamadı." << std::endl;
        return;
    }
    int adet = tamSayiOku("Adet: ");
    if (adet <= 0) {
        std::cout << "Uyarı: Ürün adedi pozitif bir tam sayı olmalıdır." << std::endl;
        return;
    }
    try {
        sepet + SepetKalemi(u, adet);   // operator+ aşırı yüklemesi
        std::cout << adet << " adet " << u->getUrunAdi() << " sepete eklendi. (Sepetteki adet: "
                  << sepet.sepettekiAdet(no) << ")" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Uyarı: " << e.what() << std::endl;
    }
}

void Magaza::sepettenCikar() {
    if (sepet.bosMu()) {
        std::cout << "Uyarı: Sepet zaten boş." << std::endl;
        return;
    }
    int no = tamSayiOku("Sepetten çıkarılacak ürün numarası: ");
    try {
        sepet - no;   // operator- aşırı yüklemesi
        std::cout << no << " numaralı ürün sepetten çıkarıldı." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Uyarı: " << e.what() << std::endl;
    }
}

void Magaza::sepetiGoruntule() const {
    std::cout << std::endl << sepet;   // operator<< aşırı yüklemesi
}

void Magaza::sepetToplaminiGoster() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Sepet toplam tutarı (indirimli): " << sepet.toplamTutar() << " TL" << std::endl;
}

Odeme* Magaza::odemeYontemiSec(double sepetTutari) {
    std::cout << std::fixed << std::setprecision(2)
              << "\nÖdeme yöntemleri:\n"
              << "1. Kredi Kartı  (" << sepetTutari << " TL)\n"
              << "2. Havale/EFT   (" << sepetTutari << " TL)\n"
              << "3. Kapıda Ödeme (" << sepetTutari + KapidaOdeme::getHizmetBedeli()
              << " TL, " << KapidaOdeme::getHizmetBedeli() << " TL hizmet bedeli dahil)" << std::endl;
    int secim = tamSayiOku("Seçiminiz: ");
    switch (secim) {
        case 1: {
            std::string sahip = metinOku("Kart sahibi: ");
            std::string kartNo = metinOku("Kart numarası (16 hane): ");
            std::string cvv = metinOku("CVV: ");
            return new KrediKarti(sahip, kartNo, cvv);
        }
        case 2: {
            std::string ad = metinOku("Gönderen adı: ");
            std::string iban = metinOku("IBAN (TR + 24 rakam): ");
            return new Havale(ad, iban);
        }
        case 3:
            return new KapidaOdeme();
        default:
            std::cout << "Uyarı: Geçersiz ödeme yöntemi." << std::endl;
            return nullptr;
    }
}

void Magaza::siparisOlustur() {
    if (sepet.bosMu()) {
        std::cout << "Uyarı: Boş sepet ile sipariş oluşturulamaz!" << std::endl;
        return;
    }
    std::string musteri = metinOku("Müşteri adı: ");
    if (musteri.empty()) {
        std::cout << "Uyarı: Müşteri adı boş olamaz." << std::endl;
        return;
    }

    // Sipariş tamamlanmadan önce stok yeterliliği tekrar kontrol edilir
    for (const SepetKalemi& k : sepet.getKalemler()) {
        if (k.getAdet() > k.getUrun()->getStokMiktari()) {
            std::cout << "Uyarı: " << k.getUrun()->getUrunAdi()
                      << " için stok yetersiz (stok: " << k.getUrun()->getStokMiktari()
                      << ", sepette: " << k.getAdet() << "). Sipariş oluşturulamadı." << std::endl;
            return;
        }
    }

    std::cout << std::endl << sepet;
    double sepetTutari = sepet.toplamTutar();

    Odeme* odeme = odemeYontemiSec(sepetTutari);   // temel sınıf işaretçisi
    if (odeme == nullptr) return;

    double tutar = odeme->odenecekTutar(sepetTutari);   // çok biçimli çağrı
    if (!odeme->odemeYap(tutar)) {                      // çok biçimli çağrı
        std::cout << "Ödeme başarısız. Sipariş oluşturulmadı, stoklar değişmedi." << std::endl;
        delete odeme;
        return;
    }

    // Faturalandırılabilir ödeme yöntemleri için fatura oluştur
    Faturalandirilabilir* fatura = dynamic_cast<Faturalandirilabilir*>(odeme);
    if (fatura != nullptr)
        fatura->faturaOlustur();
    else
        std::cout << "(" << odeme->getYontemAdi() << " için fatura teslimatta verilecektir.)" << std::endl;

    // Stoklar yalnızca başarılı siparişte azaltılır
    for (const SepetKalemi& k : sepet.getKalemler())
        k.getUrun()->stokAzalt(k.getAdet());

    siparisler.push_back(Siparis(musteri, sepet, odeme->getOdenenTutar(), odeme->getYontemAdi()));
    std::cout << "Sipariş başarıyla oluşturuldu. Sipariş No: "
              << siparisler.back().getSiparisNo() << std::endl;

    sepet.temizle();
    delete odeme;   // dinamik ödeme nesnesi serbest bırakılır
}

void Magaza::siparisleriListele() const {
    std::cout << "\n--- TAMAMLANAN SİPARİŞLER ---" << std::endl;
    if (siparisler.empty()) {
        std::cout << "Henüz tamamlanan sipariş yok." << std::endl;
        return;
    }
    for (const Siparis& s : siparisler)
        s.bilgiYazdir();
}

void Magaza::toplamSiparisSayisiniGoster() const {
    std::cout << "Toplam tamamlanan sipariş sayısı: "
              << Siparis::getToplamSiparisSayisi() << std::endl;
}

void Magaza::toplamTahsilatiGoster() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Toplam tahsilat tutarı: " << Siparis::getToplamTahsilat() << " TL" << std::endl;
}

void Magaza::urunFiyatiGuncelle() {
    int no = tamSayiOku("Fiyatı güncellenecek ürün numarası: ");
    Urun* u = urunBul(no);
    if (u == nullptr) {
        std::cout << "Uyarı: " << no << " numaralı ürün bulunamadı." << std::endl;
        return;
    }
    double fiyat = ondalikOku("Yeni birim fiyat (TL): ");
    try {
        u->setBirimFiyat(fiyat);
        std::cout << "Fiyat güncellendi. (Tamamlanmış siparişler etkilenmez.)" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Uyarı: " << e.what() << std::endl;
    }
}

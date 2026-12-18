#ifndef URUN_H
#define URUN_H

#include <string>

// Soyut temel sınıf: tüm ürün türlerinin ortak özelliklerini tutar.
// fiyatHesapla() saf sanal olduğu için Urun türünden nesne oluşturulamaz.
class Urun {
private:
    int urunNo;
    std::string urunAdi;
    double birimFiyat;
    int stokMiktari;

public:
    Urun(int urunNo, const std::string& urunAdi, double birimFiyat, int stokMiktari);
    virtual ~Urun();   // soyut temel sınıfta sanal yıkıcı

    // Getter fonksiyonları (kapsülleme)
    int getUrunNo() const;
    std::string getUrunAdi() const;
    double getBirimFiyat() const;
    int getStokMiktari() const;

    // Setter fonksiyonları doğrulama yapar, hatalı değerde istisna fırlatır
    void setBirimFiyat(double yeniFiyat);
    void setStokMiktari(int yeniStok);
    void stokAzalt(int adet);

    // Saf sanal fonksiyonlar: her alt sınıf kendine göre gerçekleştirir
    virtual double fiyatHesapla() const = 0;   // indirimli birim fiyat
    virtual double getIndirimOrani() const = 0;
    virtual std::string getTurAdi() const = 0;
    virtual std::string ekBilgi() const = 0;   // garanti / beden / yazar

    // Ortak bilgi yazdırma fonksiyonu (sanal)
    virtual void bilgiYazdir() const;
};

#endif

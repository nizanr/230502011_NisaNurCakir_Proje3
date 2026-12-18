#include <iostream>
#include "Magaza.h"
#include "Yardimci.h"

#ifdef _WIN32
#include <windows.h>
#endif

void menuYazdir() {
    std::cout << "\n========== E-TİCARET SİPARİŞ SİSTEMİ ==========\n"
              << " 1. Sisteme yeni ürün ekle\n"
              << " 2. Kayıtlı ürünleri listele\n"
              << " 3. Ürün numarasına göre ürün ara\n"
              << " 4. Sepete ürün ekle\n"
              << " 5. Sepetten ürün çıkar\n"
              << " 6. Sepeti görüntüle\n"
              << " 7. Sepet toplam tutarını hesapla\n"
              << " 8. Ödeme yöntemi seç ve sipariş oluştur\n"
              << " 9. Tamamlanan siparişleri listele\n"
              << "10. Toplam sipariş sayısını görüntüle\n"
              << "11. Toplam tahsilat tutarını görüntüle\n"
              << "12. Ürün fiyatı güncelle\n"
              << " 0. Çıkış\n"
              << "===============================================" << std::endl;
}

int main() {
#ifdef _WIN32
    // Windows konsolunda Türkçe karakterlerin düzgün görünmesi için
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Magaza magaza;
    magaza.ornekUrunleriYukle();

    int secim;
    do {
        menuYazdir();
        secim = tamSayiOku("Seçiminiz: ");
        switch (secim) {
            case 1:  magaza.urunEkle(); break;
            case 2:  magaza.urunleriListele(); break;
            case 3:  magaza.urunAra(); break;
            case 4:  magaza.sepeteEkle(); break;
            case 5:  magaza.sepettenCikar(); break;
            case 6:  magaza.sepetiGoruntule(); break;
            case 7:  magaza.sepetToplaminiGoster(); break;
            case 8:  magaza.siparisOlustur(); break;
            case 9:  magaza.siparisleriListele(); break;
            case 10: magaza.toplamSiparisSayisiniGoster(); break;
            case 11: magaza.toplamTahsilatiGoster(); break;
            case 12: magaza.urunFiyatiGuncelle(); break;
            case 0:  std::cout << "Programdan çıkılıyor. İyi günler!" << std::endl; break;
            default: std::cout << "Uyarı: Geçersiz seçim, lütfen 0-12 arasında bir değer giriniz." << std::endl;
        }
    } while (secim != 0);

    return 0;   // magaza nesnesinin yıkıcısı ürünleri siler
}

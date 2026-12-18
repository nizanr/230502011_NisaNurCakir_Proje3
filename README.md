# 230502011_NisaNurCakir_Proje3
Nesneye Yönelik Programlama 3. proje ödevidir.

E-TİCARET SİPARİŞ VE ÖDEME YÖNETİM SİSTEMİ (C++)

DERLEME (VS Code)
  - Klasörü VS Code ile açın, Ctrl+Shift+B ile derleyin (.vscode/tasks.json).
  - Ya da terminalde:  g++ -std=c++17 -Wall *.cpp -o eticaret
  - Çalıştırma:  Windows: eticaret.exe   Linux/macOS: ./eticaret
  - Not: Tüm .cpp dosyaları birlikte derlenmelidir. VS Code'un tek dosya
    "Run C/C++ File" butonu sadece main.cpp'yi derlediği için hata verir.

VARSAYIMLAR (ödev metninde verilmediği için seçildi, gerekirse değiştirin)
  - İndirimli fiyat = birimFiyat * (1 - indirimOranı)
  - İndirim oranları: Elektronik %10, Giyim %20, Kitap %5
      (ElektronikUrun.cpp, GiyimUrunu.cpp, Kitap.cpp içindeki INDIRIM_ORANI)
  - Kredi kartı: kart no 16 rakam, CVV 3 rakam olmalı
  - Havale: IBAN "TR" + 24 rakam (26 karakter) olmalı
  - Kapıda ödeme: sepet tutarına 50 TL hizmet bedeli eklenir
  - Sipariş numaraları 1001'den başlar
  - Program açılışta 4 örnek ürünle başlar (Magaza::ornekUrunleriYukle)
  - Menüye ek olarak "12. Ürün fiyatı güncelle" eklendi; fiyat değişince
    tamamlanmış siparişlerin eski fiyatlarla korunduğunu göstermek için.

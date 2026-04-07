## Proje Adı : 
**Akıllı Kargo ve Depolama Hesaplama Sistemi**

## Projenin AMACI:

Kullanıcıdan bir ürün boyut, ağırlık, fiyat ve depolama bilgilerini alıp şunları hesaplayan bir C programı.
* Kargonun hacmini hesaplama
* Paketleme sonrası toplam maliyeti bulma
* Faizli fiyat hesabı yapma
* Birim dönüşümleri yapma 
* Veri depolama
* İşaretli /işaretsiz sayı mantığını kullanarak veri sınırlarını yorumlama
* Getchar ve putchar ile basit karakter tabanlı seçim yaptırma 



## Proje Senaryosu
Bir lojistik firması için mini bir hesaplama ekranı hazırlama.
**Kullanıcı** 
 - Ürünün enini girer
 - Boyunu girer
 - Yüksekliğini girer
 - Ağırlığını girer
 - Birim Fiyatını girer
 - Kaç adet ürün olduğunu girer
 - Ödeme tipini girer
 - Veri depolama ihtiyacını girer

 **Program da:**
  1. Koli hacmini hesaplar
  2. Toplam ürün maliyetini bulur
  3. Kargo ücretini hesaplar
  4. Taksitli ödeme varsa faiz ekler
  5. cm ->m, gram ->kg, byte ->KB/MB dönüşümü yapar
  6. İşaretli / işaretsiz sayı farkı üzerinden bazı yorumlar üretir
  7. Son olarak kullanıcıya özet ekran verir


  ## Kullanılıcak Konular
* **Temel Girdi/Çıktı İşlemleri**
  - scanf, printf ile kullanıcıdan veri alma ve ekrana yazdırma
  - getchar , puthchar ile karakter tabanlı seçim yaptırma
* **Matematiksel Hesaplamalar**
  - Hacim hesaplama(eni x boyu x yüksekliği)
  - Toplam maliyet ve kargo ücreti hesaplama
  - Faizli fiyat hesabı (taksitli ödeme senaryosu)
* **Birim Dönüşümleri**
  - cm ->m
  - gram ->kg
  - byte ->KB/MB
* **Veri Depolama ve  Türler**
   - Değişken tanımlama (int,float,double,char)
   - İşaretli /işaretsiz sayı farkı ve sınırlarını yorumlanması
* **Kontrol Yapıları**
  - Koşullu ifadeler(if, else,switch)
  - Döngüler(for, While)
* **Program Akışı ve Özet Çıktı**
  - Hesaplamaların adım adım yapılması
  - Sonuçların kullanıcıya özet ekran şeklinde sunulması



## Kurulum ve Çalıştırma 
**Programı derlemek ve çalıştırmak için:**

'''bash
gcc cargo.c -o cargo
./cargo


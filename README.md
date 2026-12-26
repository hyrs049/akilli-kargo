# Akıllı Kargo — Kargo Maliyet Hesaplayıcı

C11 ile yazılmış, eğitim amaçlı bir konsol uygulaması. Paket ölçüleri ve ağırlığından hacim/kargo ücreti; ürün fiyatı, adet ve seçilen ek hizmetlerden sipariş toplamı hesaplar. Ayrıca fotoğraf depolama boyutu ve bazı sabit genişlikli tamsayı türlerinin sınırlarını gösterir.

> **Önemli:** Kargo ücretleri, faiz, sigorta ve hızlı teslimat bedelleri öğretici örneklerdir. Gerçek taşıyıcı tarifesi, finansal tavsiye veya ticari teklif değildir.

## Gereksinimler

- C11 uyumlu derleyici: GCC, Clang veya MSVC.
- GCC/Clang ile derlerken matematik kütüphanesi (`-lm`).

## Derleme ve çalıştırma

Linux veya macOS:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
  kargo_sistemi.c -o kargo_sistemi -lm
./kargo_sistemi
```

Windows (MinGW-w64):

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow `
  kargo_sistemi.c -o kargo_sistemi.exe -lm
.\kargo_sistemi.exe
```

## Hesaplama modeli

- Girilen uzunluk, genişlik ve yükseklik metre veya santimetre; ağırlık kilogram veya gram olabilir. Hesaplamadan önce değerler metre ve kilograma çevrilir.
- Her ürünün ayrı bir paket olduğu varsayılır. Paket hacmi `uzunluk × genişlik × yükseklik` ile hesaplanır.
- Paket başına örnek kargo ücreti `hacim (m³) × 10 TL + ağırlık (kg) × 2 TL` formülüdür. Hacim 0,5 m³'ü ve ağırlık 10 kg'ı birlikte aşarsa 50 TL; yalnızca biri aşılırsa 20 TL eklenir. Kargo toplamı paket başı tutar × adet hesabıdır.
- Ürün ara toplamı birim fiyat × adettir. Kredi kartı seçilirse ürün ve kargo ara toplamına girilen, %0–100 aralığındaki tek dönemlik basit faiz uygulanır.
- Sigorta seçilirse ara toplam ve faiz toplamının %2'si eklenir. Hızlı teslimat sipariş başına sabit 30 TL'dir.
- Her ürün fotoğrafının aynı boyutta olduğu kabul edilir. Toplam depolama `fotoğraf boyutu (byte) × adet` olarak hesaplanır; KB ve MB dönüşümünde 1024 tabanı kullanılır.
- Geçersiz, eksik, aralık dışı veya taşmaya yol açabilecek girdi hata ile reddedilir. Sayısal girişlerde ondalık ayırıcı olarak nokta (`.`) kullanılmalıdır.

## Öğrenme konuları

- C standart giriş/çıkışı ve fonksiyonlar
- Girdi doğrulama, `strtod` / `strtoumax` ile sayısal dönüşüm
- Koşullar, ölçü birimi dönüşümü ve matematiksel hesaplar
- `uint64_t` ile sınır/taşma kontrolü
- Ürün, kargo, faiz, sigorta ve depolama için adım adım hesaplama

## Kaynak

- SEI CERT C, [ERR34-C: Detect errors when converting a string to a number](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/error-handling-err/err34-c/) — metinden sayıya dönüşümde geçersiz değer ve aralık hatalarını ele alma.

#include <stdio.h>
#include <math.h>
#include <string.h>

int main() {

    /* =============================================
       DEĞİŞKEN TANIMLAMALARI
       ============================================= */
    float en, boy, yukseklik, agirlik, birimFiyati;
    unsigned int adet;                  // adet negatif olamaz → unsigned int
    int boyBirim, enBirim, yukseklikBirim, agirlikBirim;
    char odemeTipi[30];
    char ozetSecim, sigortaSecim, hizliTeslimatSecim;
    float hacim, kargoUcreti, toplamFiyat, faizliFiyat;
    float kosegen, tabanAlani;
    float faizOrani;
    unsigned long toplamByte;
    int fotografBoyutu;
    float toplamKB, toplamMB;

    printf("========================================\n");
    printf("   AKILLI KARGO VE DEPOLAMA SİSTEMİ    \n");
    printf("========================================\n\n");


    /* =============================================
       MODÜL 1: ÜRÜN BİLGİSİ ALMA
       ============================================= */
    printf("--- Ürün Boyut ve Ağırlık Bilgileri ---\n");

    printf("Boyunu giriniz: ");
    scanf("%f", &boy);
    if (boy <= 0) {
        printf("HATA: Boy sıfır veya negatif olamaz!\n");
        return 1;
    }
    printf("Boy birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &boyBirim);
    if (boyBirim == 2) {
        boy = boy / 100.0f;
    }

    printf("Enini giriniz: ");
    scanf("%f", &en);
    if (en <= 0) {
        printf("HATA: En sıfır veya negatif olamaz!\n");
        return 1;
    }
    printf("En birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &enBirim);
    if (enBirim == 2) {
        en = en / 100.0f;
    }

    printf("Yüksekliğini giriniz: ");
    scanf("%f", &yukseklik);         
    if (yukseklik <= 0) {
        printf("HATA: Yükseklik sıfır veya negatif olamaz!\n");
        return 1;
    }
    printf("Yükseklik birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &yukseklikBirim);
    if (yukseklikBirim == 2) {
        yukseklik = yukseklik / 100.0f;  
    }

    printf("Ağırlığını giriniz: ");
    scanf("%f", &agirlik);
    if (agirlik <= 0) {
        printf("HATA: Ağırlık sıfır veya negatif olamaz!\n");
        return 1;
    }
    printf("Ağırlık birimini seçiniz (1 = kilogram, 2 = gram): ");
    scanf("%d", &agirlikBirim);
    if (agirlikBirim == 2) {
        agirlik = agirlik / 1000.0f;
    }

    printf("Ürünün birim fiyatını giriniz (TL): ");
    scanf("%f", &birimFiyati);
    if (birimFiyati <= 0) {
        printf("HATA: Fiyat sıfır veya negatif olamaz!\n");
        return 1;
    }

    printf("İstenen adet sayısını giriniz: ");
    scanf("%u", &adet);               
    if (adet == 0) {
        printf("HATA: Adet 0 olamaz, işlem yapılamaz!\n");
        return 1;
    }

    printf("Ödeme tipini giriniz (Kredi / Nakit / Havale): ");
    scanf("%s", odemeTipi);


    /* =============================================
       MODÜL 2: GEOMETRİK HESAPLAR
       ============================================= */
    hacim      = en * boy * yukseklik;
    tabanAlani = en * boy;
    kosegen    = (float)sqrt(en*en + boy*boy + yukseklik*yukseklik);  // ✅ sqrt + math.h

    printf("\n--- Geometrik Hesaplar ---\n");
    printf("Hacim       : %.4f m^3\n", hacim);
    printf("Taban Alanı : %.4f m^2\n", tabanAlani);
    printf("Kutu Köşegeni (uzay diyagonali): %.4f m\n", kosegen);


    /* =============================================
       MODÜL 3: AĞIRLIK VE BİRİM DÖNÜŞÜMÜ
       ============================================= */
    printf("\n--- Birim Dönüşümleri ---\n");
    printf("Boy       : %.4f m\n", boy);
    printf("En        : %.4f m\n", en);
    printf("Yükseklik : %.4f m\n", yukseklik);
    printf("Ağırlık   : %.4f kg\n", agirlik);

    if (agirlik > 50.0f) {
        printf("⚠ UYARI: Ağırlık 50 kg üzerinde! Özel taşıma gerekir.\n");
    }
    if (hacim > 1.0f) {
        printf("⚠ UYARI: Hacim çok yüksek! Ambar taşımacılığı önerilir.\n");
    }


    /* =============================================
       MODÜL 4: TOPLAM ÜRÜN MALİYETİ
       ============================================= */
    toplamFiyat = birimFiyati * (float)adet;
    printf("\n--- Maliyet Hesabı ---\n");
    printf("Toplam Ürün Maliyeti: %.2f TL\n", toplamFiyat);


    /* =============================================
       MODÜL 5: KARGO ÜCRETİ
       ============================================= */
    kargoUcreti = hacim * 10.0f + agirlik * 2.0f;

    // Mantıksal operatör kullanımı
    if (hacim > 0.5f && agirlik > 10.0f) {
        kargoUcreti += 50.0f;
        printf("Ek kargo uygulandı (hacim > 0.5 m^3 VE ağırlık > 10 kg): +50 TL\n");
    } else if (hacim > 0.5f || agirlik > 10.0f) {
        kargoUcreti += 20.0f;
        printf("Ek kargo uygulandı (hacim > 0.5 m^3 VEYA ağırlık > 10 kg): +20 TL\n");
    }

    toplamFiyat += kargoUcreti;
    printf("Kargo Ücreti        : %.2f TL\n", kargoUcreti);
    printf("Kargo Dahil Toplam  : %.2f TL\n", toplamFiyat);


    /* =============================================
       MODÜL 6: FAİZLİ ÖDEME HESABI
       ============================================= */
    if (strcmp(odemeTipi, "Kredi") == 0 || strcmp(odemeTipi, "kredi") == 0) {
        printf("\nFaiz oranını giriniz (%%): ");
        scanf("%f", &faizOrani);

        // Basit faiz
        faizliFiyat = toplamFiyat + (toplamFiyat * faizOrani / 100.0f);

        // Bileşik faiz (3 ay örneği): tutar * (1 + oran/100)^3
        float bilesiKFaiz = toplamFiyat * (float)pow(1.0f + faizOrani / 100.0f, 3);

        printf("\n--- Faiz Hesabı ---\n");
        printf("Basit Faizli Tutar (1 dönem) : %.2f TL\n", faizliFiyat);
        printf("Bileşik Faizli Tutar (3 ay)  : %.2f TL\n", bilesiKFaiz);
    } else {
        faizliFiyat = toplamFiyat;
        printf("\nFaiz uygulanmadı. Toplam: %.2f TL\n", faizliFiyat);
    }

    if (toplamFiyat > 10000.0f) {
        printf("💡 ÖNERİ: Yüksek tutarlı alışverişte sigorta düşünebilirsiniz.\n");
    }


    /* =============================================
       MODÜL 7: VERİ DEPOLAMA HESABI (Byte→KB→MB)
       ============================================= */
    printf("\n--- Veri Depolama Hesabı ---\n");
    printf("Bir ürün fotoğrafı kaç byte? ");
    scanf("%d", &fotografBoyutu);

    toplamByte = (unsigned long)fotografBoyutu * adet;
    toplamKB   = (float)toplamByte / 1024.0f;        
    toplamMB   = toplamKB / 1024.0f;

    printf("Toplam depolama ihtiyacı:\n");
    printf("  %lu Byte\n", toplamByte);
    printf("  %.2f KB\n", toplamKB);
    printf("  %.4f MB\n", toplamMB);


    /* =============================================
       İŞARETLİ / İŞARETSİZ SAYI FARKI
       ============================================= */
    printf("\n--- İşaretli / İşaretsiz Sayı Farkı ---\n");
    signed short   isaretli  = 32767;
    unsigned short isaretsiz = 65535;
    printf("signed short maks   : %d\n", isaretli);
    printf("unsigned short maks : %u\n", isaretsiz);
    printf("(İşaretsiz sayı negatif değer alamaz, ama 2 kat büyük pozitif değer taşır.)\n");


    /* =============================================
       MODÜL 8: getchar / putchar İLE KONTROL
       ============================================= */
    printf("\nKargo sigortası ister misiniz? (E/H): ");
    sigortaSecim = (char)getchar();
    while (sigortaSecim == '\n') {         // buffer temizleme
        sigortaSecim = (char)getchar();
    }
    putchar('\n');

    if (sigortaSecim == 'E' || sigortaSecim == 'e') {
        printf("✔ Kargo sigortası eklendi.\n");
        toplamFiyat += toplamFiyat * 0.02f;  // %2 sigorta primi
        printf("Sigorta primli toplam: %.2f TL\n", toplamFiyat);
    } else {
        printf("Sigorta seçilmedi.\n");
    }
    putchar(sigortaSecim);
    putchar('\n');

    printf("Hızlı teslimat ister misiniz? (E/H): ");
    hizliTeslimatSecim = (char)getchar();
    while (hizliTeslimatSecim == '\n') {
        hizliTeslimatSecim = (char)getchar();
    }
    putchar('\n');

    if (hizliTeslimatSecim == 'E' || hizliTeslimatSecim == 'e') {
        printf("✔ Hızlı teslimat seçildi. +30 TL ek ücret.\n");
        toplamFiyat += 30.0f;
    } else {
        printf("Standart teslimat seçildi.\n");
    }
    putchar(hizliTeslimatSecim);
    putchar('\n');


    /* =============================================
       ÖZET EKRANI
       ============================================= */
    printf("\nÖzet ekranını görmek ister misiniz? (E/H): ");
    ozetSecim = (char)getchar();
    while (ozetSecim == '\n') {
        ozetSecim = (char)getchar();
    }

    if (ozetSecim == 'E' || ozetSecim == 'e') {
        printf("\n========================================\n");
        printf("            ÖZET EKRANI                \n");
        printf("========================================\n");
        printf("Ödeme Tipi        : %s\n", odemeTipi);
        printf("Hacim             : %.4f m^3\n", hacim);
        printf("Kutu Köşegeni     : %.4f m\n", kosegen);
        printf("Kargo Ücreti      : %.2f TL\n", kargoUcreti);
        printf("Faizli Tutar      : %.2f TL\n", faizliFiyat);
        printf("Toplam Ödenecek   : %.2f TL\n", toplamFiyat);
        printf("Depolama İhtiyacı : %.4f MB\n", toplamMB);
        printf("========================================\n");
    } else {
        printf("Özet gösterimi atlandı.\n");
    }

    return 0;
}

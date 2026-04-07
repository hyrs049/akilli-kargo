#include <stdio.h>
#include <string.h>

int main() {
    int yukseklik, adet;
    int boyBirim, enBirim, yukseklikBirim, agirlikBirim;
    char odemeTipi[30];
    char ozetSecim;
    float en, boy, agirlik, birimFiyati;
    float hacim, kargoUcreti, toplamFiyat, faizliFiyat;

    printf("Ürünün boyut ve ağırlık bilgilerini giriniz.\n");

    printf("Boyunu giriniz: ");
    scanf("%f", &boy);
    printf("Boy birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &boyBirim);
    if (boyBirim == 2) {
        boy = boy / 100.0f; // santimetreyi metreye çevir
    }

    printf("Enini giriniz: ");
    scanf("%f", &en);
    printf("En birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &enBirim);
    if (enBirim == 2) {
        en = en / 100.0f;
    }

    printf("Yüksekliğini giriniz: ");
    scanf("%d", &yukseklik);
    printf("Yükseklik birimini seçiniz (1 = metre, 2 = santimetre): ");
    scanf("%d", &yukseklikBirim);
    if (yukseklikBirim == 2) {
        yukseklik = yukseklik / 100; // santimetreyi metreye çevir
    }

    printf("Ağırlığını giriniz: ");
    scanf("%f", &agirlik);
    printf("Ağırlık birimini seçiniz (1 = kilogram, 2 = gram): ");
    scanf("%d", &agirlikBirim);
    if (agirlikBirim == 2) {
        agirlik = agirlik / 1000.0f; // gramı kilograma çevir
    }

    printf("Ürünün birim fiyatını giriniz (TL): ");
    scanf("%f", &birimFiyati);
    printf("İstenen adet sayısını giriniz: ");
    scanf("%d", &adet);

    printf("Ödeme tipini giriniz (Kredi, Nakit, Havale): ");
    scanf("%s", odemeTipi);

    hacim = en * boy * yukseklik; // m^3
    kargoUcreti = hacim * 10.0f + agirlik * 2.0f; // örnek kargo maliyeti
    toplamFiyat = birimFiyati * adet + kargoUcreti;

    if (strcmp(odemeTipi, "Kredi") == 0 || strcmp(odemeTipi, "kredi") == 0) {
        faizliFiyat = toplamFiyat * 1.10f; // %10 faiz ekleme
    } else {
        faizliFiyat = toplamFiyat;
    }

    printf("\n--- Hesaplama Özeti ---\n");
    printf("Kargonun hacmi: %.2f m^3\n", hacim);
    printf("Paketleme sonrası toplam fiyat: %.2f TL\n", toplamFiyat);
    printf("Ödeme tipine göre faizli fiyat: %.2f TL\n", faizliFiyat);

    printf("\n--- Dönüşümler ---\n");
    printf("Boy: %.2f m\n", boy);
    printf("En: %.2f m\n", en);
    printf("Yükseklik: %d m\n", yukseklik);
    printf("Ağırlık: %.2f kg\n", agirlik);

    printf("\nBasit işaretli / işaretsiz sayı farkı örneği:\n");
    signed short isaretli = 32000;
    unsigned short isaretsiz = 65000;
    printf("İşaretli short: %d, işaretsiz unsigned short: %u\n", isaretli, isaretsiz);

    printf("\nÖzet ekranını görmek ister misiniz? (E/H): ");
    scanf(" %c", &ozetSecim);
    if (ozetSecim == 'E' || ozetSecim == 'e') {
        printf("Özet gösteriliyor...\n");
        printf("Ödeme tipi: %s\n", odemeTipi);
        printf("Kargo ücreti: %.2f TL\n", kargoUcreti);
    } else {
        printf("Özet gösterimini atladınız.\n");
    }

    return 0;
}

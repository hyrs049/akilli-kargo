#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 128

static bool is_finite_number(double value)
{
    return value <= DBL_MAX && value >= -DBL_MAX;
}

static bool read_line(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;

    fputs(prompt, stdout);
    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        fputs("\nHata: Girdi okunamadi.\n", stderr);
        return false;
    }

    length = strlen(buffer);
    if (length > 0U && buffer[length - 1U] == '\n') {
        buffer[length - 1U] = '\0';
    } else if (!feof(stdin)) {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
        }
        fputs("Hata: Girdi izin verilen uzunlugu asti.\n", stderr);
        return false;
    }

    return true;
}

static bool read_positive_double(const char *prompt, double *value)
{
    char input[INPUT_SIZE];
    char *end;
    double parsed;

    if (!read_line(prompt, input, sizeof input)) {
        return false;
    }

    errno = 0;
    parsed = strtod(input, &end);
    if (end == input) {
        fputs("Hata: Gecerli bir sayi girilmedi.\n", stderr);
        return false;
    }
    while (isspace((unsigned char)*end) != 0) {
        ++end;
    }
    if (*end != '\0' || errno == ERANGE || !is_finite_number(parsed) || parsed <= 0.0) {
        fputs("Hata: Pozitif ve sonlu bir sayi girilmelidir.\n", stderr);
        return false;
    }

    *value = parsed;
    return true;
}

static bool read_nonnegative_double(const char *prompt, double *value)
{
    char input[INPUT_SIZE];
    char *end;
    double parsed;

    if (!read_line(prompt, input, sizeof input)) {
        return false;
    }

    errno = 0;
    parsed = strtod(input, &end);
    if (end == input) {
        fputs("Hata: Gecerli bir sayi girilmedi.\n", stderr);
        return false;
    }
    while (isspace((unsigned char)*end) != 0) {
        ++end;
    }
    if (*end != '\0' || errno == ERANGE || !is_finite_number(parsed) || parsed < 0.0) {
        fputs("Hata: Sifir veya pozitif, sonlu bir sayi girilmelidir.\n", stderr);
        return false;
    }

    *value = parsed;
    return true;
}

static bool read_positive_uint64(const char *prompt, uint64_t maximum, uint64_t *value)
{
    char input[INPUT_SIZE];
    char *end;
    uintmax_t parsed;

    if (!read_line(prompt, input, sizeof input)) {
        return false;
    }
    {
        const char *first_nonspace = input;
        while (isspace((unsigned char)*first_nonspace) != 0) {
            ++first_nonspace;
        }
        if (*first_nonspace == '-') {
            fputs("Hata: Negatif olmayan bir tam sayi girilmelidir.\n", stderr);
            return false;
        }
    }

    errno = 0;
    parsed = strtoumax(input, &end, 10);
    if (end == input) {
        fputs("Hata: Gecerli bir tam sayi girilmedi.\n", stderr);
        return false;
    }
    while (isspace((unsigned char)*end) != 0) {
        ++end;
    }
    if (*end != '\0' || errno == ERANGE || parsed == 0U || parsed > maximum) {
        fputs("Hata: Pozitif, tam ve izin verilen aralikta bir sayi girilmelidir.\n", stderr);
        return false;
    }

    *value = (uint64_t)parsed;
    return true;
}

static bool read_choice(const char *prompt, uint64_t minimum, uint64_t maximum,
                        uint64_t *choice)
{
    char input[INPUT_SIZE];
    char *end;
    uintmax_t parsed;

    if (!read_line(prompt, input, sizeof input)) {
        return false;
    }

    errno = 0;
    parsed = strtoumax(input, &end, 10);
    if (end == input) {
        fputs("Hata: Gecerli bir secenek girilmedi.\n", stderr);
        return false;
    }
    while (isspace((unsigned char)*end) != 0) {
        ++end;
    }
    if (*end != '\0' || errno == ERANGE || parsed < minimum || parsed > maximum) {
        fprintf(stderr, "Hata: Secim %" PRIu64 " ile %" PRIu64 " arasinda olmalidir.\n",
                minimum, maximum);
        return false;
    }

    *choice = (uint64_t)parsed;
    return true;
}

static bool read_yes_no(const char *prompt, bool *answer)
{
    char input[INPUT_SIZE];
    char choice;

    if (!read_line(prompt, input, sizeof input)) {
        return false;
    }
    if (input[0] == '\0') {
        fputs("Hata: E veya H girilmelidir.\n", stderr);
        return false;
    }
    choice = (char)toupper((unsigned char)input[0]);
    if (input[1] != '\0' || (choice != 'E' && choice != 'H')) {
        fputs("Hata: E veya H girilmelidir.\n", stderr);
        return false;
    }

    *answer = choice == 'E';
    return true;
}

static bool read_measurement(const char *name, const char *unit_prompt,
                             double *meters)
{
    char prompt[INPUT_SIZE];
    double amount;
    uint64_t unit;

    (void)snprintf(prompt, sizeof prompt, "%s miktarini girin: ", name);
    if (!read_positive_double(prompt, &amount)) {
        return false;
    }
    if (!read_choice(unit_prompt, 1U, 2U, &unit)) {
        return false;
    }

    *meters = unit == 1U ? amount : amount / 100.0;
    if (*meters <= 0.0 || !is_finite_number(*meters)) {
        fputs("Hata: Birim donusumu gecerli bir olcu uretmedi.\n", stderr);
        return false;
    }
    return true;
}

static bool calculate_and_print(void)
{
    double length;
    double width;
    double height;
    double weight;
    double unit_price;
    double volume;
    double diagonal;
    double product_subtotal;
    double freight_per_package;
    double freight_total;
    double subtotal;
    double interest = 0.0;
    double insurance = 0.0;
    double expedited_delivery = 0.0;
    double total;
    double interest_rate;
    uint64_t weight_unit;
    uint64_t count;
    uint64_t payment;
    uint64_t photo_bytes;
    uint64_t stored_bytes;
    bool wants_insurance;
    bool wants_express;
    bool wants_summary;

    puts("========================================");
    puts("       KARGO MALIYET HESAPLAYICI");
    puts("========================================");
    puts("Her urun bir paket kabul edilir. Olculer icin 1=metre, 2=santimetre.");

    if (!read_measurement("Uzunluk", "Uzunluk birimi (1=metre, 2=santimetre): ",
                          &length) ||
        !read_measurement("Genislik", "Genislik birimi (1=metre, 2=santimetre): ",
                          &width) ||
        !read_measurement("Yukseklik", "Yukseklik birimi (1=metre, 2=santimetre): ",
                          &height) ||
        !read_positive_double("Agirlik miktarini girin: ", &weight) ||
        !read_choice("Agirlik birimi (1=kilogram, 2=gram): ", 1U, 2U, &weight_unit) ||
        !read_positive_double("Birim urun fiyatini girin (TL): ", &unit_price) ||
        !read_positive_uint64("Paket/urun adedini girin: ", UINT64_MAX, &count) ||
        !read_choice("Odeme (1=nakit, 2=havale, 3=kredi karti): ", 1U, 3U, &payment)) {
        return false;
    }

    if (weight_unit == 2U) {
        weight /= 1000.0;
    }
    if (weight <= 0.0 || !is_finite_number(weight)) {
        fputs("Hata: Birim donusumu gecerli bir agirlik uretmedi.\n", stderr);
        return false;
    }

    volume = length * width * height;
    diagonal = sqrt(length * length + width * width + height * height);
    product_subtotal = unit_price * (double)count;
    freight_per_package = volume * 10.0 + weight * 2.0;
    if (volume > 0.5 && weight > 10.0) {
        freight_per_package += 50.0;
    } else if (volume > 0.5 || weight > 10.0) {
        freight_per_package += 20.0;
    }
    freight_total = freight_per_package * (double)count;
    subtotal = product_subtotal + freight_total;

    if (!is_finite_number(volume) || !is_finite_number(diagonal) ||
        !is_finite_number(product_subtotal) || !is_finite_number(freight_per_package) ||
        !is_finite_number(freight_total) || !is_finite_number(subtotal)) {
        fputs("Hata: Hesaplama sayisal sinirlari asti.\n", stderr);
        return false;
    }

    if (payment == 3U) {
        if (!read_nonnegative_double("Tek donemlik basit faiz oranini girin (%): ",
                                     &interest_rate)) {
            return false;
        }
        if (interest_rate > 100.0) {
            fputs("Hata: Faiz orani 0 ile 100 arasinda olmalidir.\n", stderr);
            return false;
        }
        interest = subtotal * interest_rate / 100.0;
    }

    if (!read_positive_uint64("Bir urun fotografi kac byte? ",
                              UINT64_MAX / count, &photo_bytes)) {
        return false;
    }
    stored_bytes = photo_bytes * count;

    if (!read_yes_no("Kargo sigortasi ister misiniz? (E/H): ", &wants_insurance) ||
        !read_yes_no("Siparis basina hizli teslimat ister misiniz? (E/H): ",
                     &wants_express) ||
        !read_yes_no("Ozet ekranini gormek ister misiniz? (E/H): ", &wants_summary)) {
        return false;
    }

    if (wants_insurance) {
        insurance = (subtotal + interest) * 0.02;
    }
    if (wants_express) {
        expedited_delivery = 30.0;
    }
    total = subtotal + interest + insurance + expedited_delivery;
    if (!is_finite_number(interest) || !is_finite_number(insurance) ||
        !is_finite_number(total)) {
        fputs("Hata: Toplam tutar sayisal sinirlari asti.\n", stderr);
        return false;
    }

    puts("\n--- Hesaplama ---");
    printf("Paket hacmi                  : %.4f m^3\n", volume);
    printf("Paket agirligi               : %.4f kg\n", weight);
    printf("Paket kosegeni               : %.4f m\n", diagonal);
    printf("Urunler ara toplami          : %.2f TL\n", product_subtotal);
    printf("Paket basi kargo             : %.2f TL\n", freight_per_package);
    printf("Toplam kargo (%" PRIu64 " paket)      : %.2f TL\n", count, freight_total);
    printf("Ara toplam                   : %.2f TL\n", subtotal);
    printf("Faiz                         : %.2f TL\n", interest);
    printf("Sigorta                      : %.2f TL\n", insurance);
    printf("Hizli teslimat               : %.2f TL\n", expedited_delivery);
    printf("Fotograf depolama            : %" PRIu64 " byte (%.2f KB, %.4f MB)\n",
           stored_bytes, (double)stored_bytes / 1024.0,
           (double)stored_bytes / (1024.0 * 1024.0));

    if (wants_summary) {
        puts("\n--- Siparis Ozeti ---");
        printf("Odeme yontemi                : %s\n",
               payment == 1U ? "Nakit" : payment == 2U ? "Havale" : "Kredi karti");
        printf("Paket adedi                  : %" PRIu64 "\n", count);
        printf("Odenecek toplam               : %.2f TL\n", total);
    }

    puts("\n--- Tamsayi turu ornegi ---");
    printf("int16_t alt/ust sinir         : %" PRId16 " / %" PRId16 "\n",
           INT16_MIN, INT16_MAX);
    printf("uint16_t alt/ust sinir        : 0 / %" PRIu16 "\n", UINT16_MAX);
    puts("Isaretsiz tur negatif deger tutmaz; kesin araliklar sabit genislikli turle belirtilmistir.");
    return true;
}

int main(void)
{
    return calculate_and_print() ? EXIT_SUCCESS : EXIT_FAILURE;
}

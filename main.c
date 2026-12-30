#include <stdio.h>

struct Urun {
    char ad[50];
    double kalori;
};

// "Balık 350" gibi bir satiri urun adi ve sayiya ayirir; basariliysa 1 dondurur
int satirCoz(const char *satir, char *ad, double *sayi) {
    int i = 0, j = 0, rakam = 0;/* i satır dizisinde kaçıncı karakterde oldugumuzu tutan sayaç,j ad dizisine kaç karakter yazdığımızı tutan sayaç,rakam satırda en az 1 rakam okuyup okumadıgımızı tutan bayrak*/

    while (satir[i] == ' ' || satir[i] == '\t') i++;
    while (satir[i] != '\0' && satir[i] != ' ' && satir[i] != '\t' &&
           satir[i] != '\n' && satir[i] != '\r') {
        if (j < 49) ad[j++] = satir[i];
        i++; /*if'in dışında olma sebebi 49 harften uzun bir isim gelirse i ilerlemeye devam etsin ki sonsuz döngüye girmesin*/
    }
    ad[j] = '\0';

    while (satir[i] == ' ' || satir[i] == '\t') i++;
    *sayi = 0.0;
    while (satir[i] >= '0' && satir[i] <= '9') { /* sayı ve harf varmı kontrolü*/
        *sayi = *sayi * 10.0 + (satir[i] - '0'); /*kod sayı gördükçe tek rakam gibi görüyor ama basamaklı bir sayı olduğu için hesap makinesi mantığı gibi rakam sola kaydıkça basamak değeri 10 katına çıkıyor rakam görene kadar devam ediyor.*/
        rakam = 1;
        i++;
    }
    if (satir[i] == '.') {
        i++; /*üstte yaptığımızın aynısı ondalıklı hali için yazdığımız kod*/
        double carpan = 0.1;
        while (satir[i] >= '0' && satir[i] <= '9') {
            *sayi += (satir[i] - '0') * carpan;
            carpan *= 0.1;
            rakam = 1;
            i++;
        }
    }
    return (j > 0 && rakam); /*karakter ve rakam varsa maine döner yoksa 0 döndürür*/
}

int main(void) {
    struct Urun menu[100];
    int urunSayisi = 0, secim = 0;
    double toplam = 0.0, porsiyon = 0.0;
    char satir[100], ad[50];

    // 1. kalori.txt dosyasini okuma ve menu dizisini doldurma işlemi
    FILE *f = fopen("kalori.txt", "r");
    if (f == NULL) {
        printf("Hata: kalori.txt acilamadi!\n"); //dosya boşsa hata döndürür
        return 1;
    }
/*bu kod bloğunda kalori.txt dosyasını satır satır okuyup içindeki ürünleri menu dizisine kaydetmeye yarar*/
    while (fgets(satir, sizeof(satir), f) != NULL && urunSayisi < 100) {
        struct Urun *u = &menu[urunSayisi];
        if (satirCoz(satir, u->ad, &u->kalori))
            urunSayisi++;
    }
    fclose(f);

    // 2. Kullanicidan switch-case ile siparis alma ve siparis.txt'ye yazdırma işlemi
    f = fopen("siparis.txt", "w");
    if (f == NULL) {
        printf("Hata: siparis.txt olusturulamadi!\n");
        return 1;
    }
    printf("1-Balik 2-Borek 3-Hamburger 4-Makarna 5-Kabak 6-Patates\n");
    printf("7-Pilav 8-Tatli 9-Turlu 10-Ayran 11-Kola 0-Bitir\n");

    do {
        printf("\nUrun no (0 bitir): ");
        if (scanf("%d", &secim) != 1 || secim == 0) break;

        const char *secilen = NULL;  // metin adresi tutan pointer
        switch (secim) {
            case 1:  secilen = "Balik";     break;
            case 2:  secilen = "Borek";     break;
            case 3:  secilen = "Hamburger"; break;
            case 4:  secilen = "Makarna";   break;
            case 5:  secilen = "Kabak";     break;
            case 6:  secilen = "Patates";   break;
            case 7:  secilen = "Pilav";     break;
            case 8:  secilen = "Tatli";     break;
            case 9:  secilen = "Turlu";break;
            case 10: secilen = "Ayran";     break;
            case 11: secilen = "Kola";      break;
            default: printf("Gecersiz secim!\n"); continue;
        }
//porsiyonun 0.5 in katları olması koşulu
        printf("Porsiyon (0.5'in kati, ornek: 0.5, 1, 1.5): ");
        if (scanf("%lf", &porsiyon) == 1 && porsiyon > 0 &&
            porsiyon * 2.0 == (int)(porsiyon * 2.0))
            fprintf(f, "%s %.2f\n", secilen, porsiyon);
        else
            printf("Gecersiz porsiyon! 0'dan buyuk ve 0.5'in kati olmali.\n");
    } while (secim != 0);
    fclose(f);

    // 3. siparis.txt dosyasini okuma ve toplam kaloriyi hesaplama işlemi
    f = fopen("siparis.txt", "r");
    if (f == NULL) {
        printf("Hata: siparis.txt acilamadi!\n");
        return 1;
    }
/*bu kod bloğu siparis.txt dosyasını satır satır okur her siparişi menü dizisinde arar bulduğunda ise kalorisini hesaplayıp toplam üzerine ekler*/
    while (fgets(satir, sizeof(satir), f) != NULL) {
        if (!satirCoz(satir, ad, &porsiyon)) continue;

        for (int idx = 0; idx < urunSayisi; idx++) {
 /*girilen siparişlerdeki ürünleri sırayla kontrol ediyor*/
            struct Urun *u = &menu[idx];
            int c = 0;
            while (ad[c] != '\0' && ad[c] == u->ad[c]) c++;
            if (ad[c] == '\0' && u->ad[c] == '\0') {
                toplam += porsiyon * u->kalori;
                break;
            }
        }
    }
    fclose(f);

    printf("\nToplam Kalori: %.2f\n", toplam);
    return 0;
}
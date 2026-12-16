#include <stdio.h>
#include <stdlib.h>

#define SU_OZGUL_ISI 4186.0
#define MALZEME_SAYISI 8

// Kullanicidan sayi alir yanlislikla harf yazilirsa programin kilitlenmemesi icin tekrar sorar
void sayiOku(const char *mesaj, double *deger)
{
    int c;
    printf("%s", mesaj);
    while (scanf("%lf", deger) != 1) {
        while ((c = getchar()) != '\n' && c != EOF) { }
        printf("Gecersiz giris lutfen bir sayi giriniz\n%s", mesaj);
    }
}

// Kutle, uzunluk, alan, hacim, kalinlik ve guc negatif olamaz
// Negatif girilirse ternary ile isaretini ceviriyorum
void pozitifOku(const char *mesaj, double *deger)
{
    sayiOku(mesaj, deger);
    *deger = (*deger < 0) ? -(*deger) : *deger;
}

// Bolmede paydaya gelen degerler icin: sifir girilirse uyarip tekrar istiyor
void sifirOlmayanOku(const char *mesaj, double *deger)
{
    pozitifOku(mesaj, deger);
    while (*deger == 0) {
        printf("Uyari: Bu deger sifir olamaz (sifira bolme olusur) Tekrar giriniz\n");
        pozitifOku(mesaj, deger);
    }
}

// Her deneyin en ustune muhendis adi ve sicil numarasini yazan baslik
void tutanakBaslik(const char *ad, const int *sicil)
{
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis  : %s\n", ad);
    printf("Sicil No  : %d\n", *sicil);
}

// 8 sonuc icinden en yuksek ve en dusugun indisini buluyor
// Esitlikte > ve < kullandigim icin indisi kucuk olan malzeme kaliyor
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

// 8 malzemenin sonucunu alt alta, en sonda da en yuksek ve en dusugu yazdiriyor
void sonuclariYazdir(const char **malzemeler, const double *sonuc,
                     const char *sembol, const char *birim, int basamak)
{
    int i, maxI, minI;

    printf("------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : %s = %.*f %s\n", *(malzemeler + i), sembol, basamak, *(sonuc + i), birim);
    }
    printf("------------------------------------\n");

    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxI, &minI);
    printf("En yuksek : %s (%.*f %s)\n", *(malzemeler + maxI), basamak, *(sonuc + maxI), birim);
    printf("En dusuk  : %s (%.*f %s)\n", *(malzemeler + minI), basamak, *(sonuc + minI), birim);
}

// Her deneyde sonuclar icin malloc ile 8 elemanlik yer aciyorum, NULL donerse uyari veriyor
double *sonucDizisiAyir(void)
{
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) {
        printf("Hata: Bellek ayrilamadi\n");
    }
    return sonuc;
}

// Deney 1: Isi Miktari, Q = m * c * dT
void isiMiktari(const char **malzemeler, const double *ozgulIsi,
                const double *m, const double *dT,
                const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(ozgulIsi + i)) * (*dT);
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 1   : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    sonuclariYazdir(malzemeler, sonuc, "Q", "J", 2);

    if (*dT < 0) {
        printf("Yorum     : dT negatif oldugu icin cisim isi verdi\n");
    } else if (*dT > 0) {
        printf("Yorum     : dT pozitif oldugu icin cisim isi aldi\n");
    } else {
        printf("Yorum     : Sicaklik degismedigi icin isi alisverisi olmadi\n");
    }
    printf("            Ozgul isisi yuksek malzemeler ayni sicaklik farki icin daha fazla enerji ister\n");

    free(sonuc);
}

// Deney 2: Sicaklik Degisimi, dT = Q / (m * c)
void sicaklikDegisimi(const char **malzemeler, const double *ozgulIsi,
                      const double *Q, const double *m,
                      const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*Q) / ((*m) * (*(ozgulIsi + i)));
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 2   : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    sonuclariYazdir(malzemeler, sonuc, "dT", "C", 2);
    printf("Yorum     : Ozgul isisi dusuk malzemeler ayni enerjiyle daha cok isinir\n");

    free(sonuc);
}

// Deney 3: Kutle Olcumu, m = ozkutle * V
void kutleOlcumu(const char **malzemeler, const double *ozkutle,
                 const double *V, const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(ozkutle + i)) * (*V);
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 3   : Kutle Olcumu (V = %.6f m3)\n", *V);
    sonuclariYazdir(malzemeler, sonuc, "m", "kg", 2);
    printf("Yorum     : Ozkutlesi yuksek malzeme ayni hacimde daha agir gelir\n");

    free(sonuc);
}

// Deney 4: Isi Sigasi, C = ozkutle * V * c (once kutle bulunur)
void isiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgulIsi,
               const double *V, const char *ad, const int *sicil)
{
    int i;
    double kutle;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(ozkutle + i)) * (*V);
        *(sonuc + i) = kutle * (*(ozgulIsi + i));
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 4   : Isi Sigasi (V = %.6f m3)\n", *V);
    sonuclariYazdir(malzemeler, sonuc, "C", "J/K", 2);
    printf("Yorum     : Isi sigasi buyuk olan malzemenin sicakligini 1 K artirmak icin daha cok isi gerekir\n");

    free(sonuc);
}

// Deney 5: Boyca Uzama, dL = L0 * alfa * dT, L = L0 + dL
void boycaUzama(const char **malzemeler, const double *uzamaKatsayi,
                const double *L0, const double *dT,
                const char *ad, const int *sicil)
{
    int i, maxI, minI;
    double dL;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    tutanakBaslik(ad, sicil);
    printf("Deney 5   : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        dL = (*L0) * (*(uzamaKatsayi + i)) * (*dT);
        *(sonuc + i) = dL * 1000.0;   // metreyi mm'ye cevirip diziye yaziyorum
        printf("%-10s : dL = %.2f mm, L = %.6f m\n", *(malzemeler + i), *(sonuc + i), *L0 + dL);
    }
    printf("------------------------------------\n");

    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxI, &minI);
    printf("En yuksek : %s (%.2f mm)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f mm)\n", *(malzemeler + minI), *(sonuc + minI));

    if (*dT < 0) {
        printf("Yorum     : Sicaklik azaldigi icin cubuklar kisaldi\n");
    } else {
        printf("Yorum     : Uzama katsayisi buyuk olan malzeme ayni sicaklik artisinda daha cok uzar\n");
    }

    free(sonuc);
}

// Deney 6: Hacimce Genlesme, dV = V0 * (3 * alfa) * dT
void hacimceGenlesme(const char **malzemeler, const double *uzamaKatsayi,
                     const double *V0, const double *dT,
                     const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*V0) * (3 * (*(uzamaKatsayi + i))) * (*dT) * 1000000.0;   // sonuc m3 cikiyor, cm3'e ceviriyorum
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 6   : Hacimce Genlesme (V0 = %.6f m3, dT = %.2f C)\n", *V0, *dT);
    sonuclariYazdir(malzemeler, sonuc, "dV", "cm3", 2);

    if (*dT < 0) {
        printf("Yorum     : Sicaklik azaldigi icin cisimlerin hacmi kuculdu\n");
    } else {
        printf("Yorum     : Hacimce genlesme katsayisi 3*alfa oldugu icin uzama katsayisi buyuk olan malzeme daha cok genlesir\n");
    }

    free(sonuc);
}

// Deney 7: Isi Iletimi, P = k * A * (T1 - T2) / d
void isiIletimi(const char **malzemeler, const double *iletkenlik,
                const double *A, const double *d, const double *T1, const double *T2,
                const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(iletkenlik + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 7   : Isi Iletimi (A = %.2f m2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n", *A, *d, *T1, *T2);
    sonuclariYazdir(malzemeler, sonuc, "P", "W", 2);

    if (*T1 > *T2) {
        printf("Yorum     : Isi sicak taraftan (T1) soguk tarafa (T2) akiyor\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : T2 tarafi daha sicak, isi T2'den T1'e dogru akiyor (P negatif)\n");
    } else {
        printf("Yorum     : Iki taraf ayni sicaklikta oldugu icin isi akisi olmadi\n");
    }
    printf("            Isi iletkenligi buyuk olan malzemeden birim zamanda daha cok isi gecer\n");

    free(sonuc);
}

// Deney 8: Isitici Suresi, t = m * c * dT / P
void isiticiSuresi(const char **malzemeler, const double *ozgulIsi,
                   const double *m, const double *dT, const double *P,
                   const char *ad, const int *sicil)
{
    int i, maxI, minI, dakika;
    double saniye;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    tutanakBaslik(ad, sicil);
    printf("Deney 8   : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", *m, *dT, *P);
    printf("------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(ozgulIsi + i)) * (*dT) / (*P);
        dakika = (int)(*(sonuc + i) / 60);
        saniye = *(sonuc + i) - dakika * 60;
        printf("%-10s : t = %.2f s (%d dk : %05.2f sn)\n", *(malzemeler + i), *(sonuc + i), dakika, saniye);
    }
    printf("------------------------------------\n");

    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxI, &minI);
    printf("En yuksek : %s (%.2f s)\n", *(malzemeler + maxI), *(sonuc + maxI));
    printf("En dusuk  : %s (%.2f s)\n", *(malzemeler + minI), *(sonuc + minI));
    printf("Yorum     : Ozgul isisi buyuk olan malzemeyi ayni guce sahip isitici daha uzun surede isitir\n");

    free(sonuc);
}

// Deney 9: Isil Denge, Tson = (m1*c*T1 + m2*csu*T2) / (m1*c + m2*csu)
void isilDenge(const char **malzemeler, const double *ozgulIsi,
               const double *m1, const double *T1, const double *m2, const double *T2,
               const char *ad, const int *sicil)
{
    int i;
    double *sonuc = sonucDizisiAyir();
    if (sonuc == NULL) return;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = ((*m1) * (*(ozgulIsi + i)) * (*T1) + (*m2) * SU_OZGUL_ISI * (*T2))
                     / ((*m1) * (*(ozgulIsi + i)) + (*m2) * SU_OZGUL_ISI);
    }

    tutanakBaslik(ad, sicil);
    printf("Deney 9   : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg su, T2 = %.2f C)\n", *m1, *T1, *m2, *T2);
    sonuclariYazdir(malzemeler, sonuc, "Tson", "C", 2);

    if (*T1 > *T2) {
        printf("Yorum     : Malzeme isi verdi, su isi aldi\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Su isi verdi, malzeme isi aldi\n");
    } else {
        printf("Yorum     : Sicakliklar esit oldugu icin isi alisverisi olmadi\n");
    }
    printf("            Ozgul isisi buyuk olan malzeme denge sicakligini kendi sicakligina daha cok yaklastirir\n");

    free(sonuc);
}

int main() {
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus",
                                 "Altin", "Kursun", "Titanyum", "Cam"};
    double ozgulIsi[8]     = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[8]      = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double uzamaKatsayi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double iletkenlik[8]   = {237, 401, 80, 429, 318, 35, 22, 1.0};

    char ad[50];
    int sicil;
    double sicilOkunan;

    printf("Deneyden Sorumlu Muhendis: ");
    scanf(" %49[^\n]", ad);
    sayiOku("Sicil Numarasi: ", &sicilOkunan);
    sicil = (int)sicilOkunan;

    double secimOkunan;
    int secim;
    int deneySayisi = 0;
    double m, dT, Q, V, L0, A, d, T1, T2, P, m1, m2;

    while (1) {
        printf("\n========== DENEY MENUSU ==========\n");
        printf("1. Isi Miktari\n");
        printf("2. Sicaklik Degisimi\n");
        printf("3. Kutle Olcumu\n");
        printf("4. Isi Sigasi\n");
        printf("5. Boyca Uzama\n");
        printf("6. Hacimce Genlesme\n");
        printf("7. Isi Iletimi\n");
        printf("8. Isitici Suresi\n");
        printf("9. Isil Denge (Kalorimetre)\n");
        printf("0. Cikis\n");
        sayiOku("Seciminiz: ", &secimOkunan);
        secim = (int)secimOkunan;

        if (secim == 0) {
            break;
        }
        if (secim < 0 || secim > 9 || secimOkunan != secim) {
            printf("Gecersiz secim! 0-9 arasinda bir sayi giriniz\n");
            continue;
        }

        switch (secim) {
            case 1:
                pozitifOku("Kutle m (kg): ", &m);
                sayiOku("Sicaklik degisimi dT (C): ", &dT);
                isiMiktari(malzemeler, ozgulIsi, &m, &dT, ad, &sicil);
                break;
            case 2:
                sayiOku("Verilen isi Q (J): ", &Q);
                sifirOlmayanOku("Kutle m (kg): ", &m);
                sicaklikDegisimi(malzemeler, ozgulIsi, &Q, &m, ad, &sicil);
                break;
            case 3:
                pozitifOku("Numune hacmi V (m3): ", &V);
                kutleOlcumu(malzemeler, ozkutle, &V, ad, &sicil);
                break;
            case 4:
                pozitifOku("Numune hacmi V (m3): ", &V);
                isiSigasi(malzemeler, ozkutle, ozgulIsi, &V, ad, &sicil);
                break;
            case 5:
                pozitifOku("Cubugun ilk boyu L0 (m): ", &L0);
                sayiOku("Sicaklik degisimi dT (C): ", &dT);
                boycaUzama(malzemeler, uzamaKatsayi, &L0, &dT, ad, &sicil);
                break;
            case 6:
                pozitifOku("Ilk hacim V0 (m3): ", &V);
                sayiOku("Sicaklik degisimi dT (C): ", &dT);
                hacimceGenlesme(malzemeler, uzamaKatsayi, &V, &dT, ad, &sicil);
                break;
            case 7:
                pozitifOku("Levha alani A (m2): ", &A);
                sifirOlmayanOku("Levha kalinligi d (m): ", &d);
                sayiOku("Sicak taraf T1 (C): ", &T1);
                sayiOku("Soguk taraf T2 (C): ", &T2);
                isiIletimi(malzemeler, iletkenlik, &A, &d, &T1, &T2, ad, &sicil);
                break;
            case 8:
                pozitifOku("Kutle m (kg): ", &m);
                sayiOku("Istenen sicaklik artisi dT (C): ", &dT);
                while (dT < 0) {
                    printf("Uyari: Isitici sogutma yapamaz dT negatif olamaz Tekrar giriniz\n");
                    sayiOku("Istenen sicaklik artisi dT (C): ", &dT);
                }
                sifirOlmayanOku("Isitici gucu P (W): ", &P);
                isiticiSuresi(malzemeler, ozgulIsi, &m, &dT, &P, ad, &sicil);
                break;
            case 9:
                pozitifOku("Malzeme kutlesi m1 (kg): ", &m1);
                sayiOku("Malzeme sicakligi T1 (C): ", &T1);
                pozitifOku("Su kutlesi m2 (kg): ", &m2);
                sayiOku("Su sicakligi T2 (C): ", &T2);
                while (m1 == 0 && m2 == 0) {
                    printf("Uyari: m1 ve m2 ayni anda sifir olamaz (sifira bolme olusur) Iki degeri tekrar giriniz\n");
                    pozitifOku("Malzeme kutlesi m1 (kg): ", &m1);
                    pozitifOku("Su kutlesi m2 (kg): ", &m2);
                }
                isilDenge(malzemeler, ozgulIsi, &m1, &T1, &m2, &T2, ad, &sicil);
                break;
        }
        deneySayisi++;
    }

    printf("\n========== OTURUM OZETI ==========\n");
    printf("Muhendis  : %s\n", ad);
    printf("Sicil No  : %d\n", sicil);
    printf("Bu oturumda yapilan deney sayisi: %d\n", deneySayisi);
    printf("Oturum Kapatildi\n");
    return 0;
}

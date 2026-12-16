#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0 // Suyun ozisi sabiti (J/kg.C)

// Fonksiyon bildirimleri
double sayiAl(char *mesaj);
int tamSayiAl(char *mesaj);
void isil_denge(char *isim, char *lab_sicil, char **malzemeler, double *c, double c_su);
void isitici_suresi(char *isim, char *lab_sicil, char **malzemeler, double *c);
void isi_iletimi(char *isim, char *lab_sicil, char **malzemeler, double *k);
void hacimce_genlesme(char *isim, char *lab_sicil, char **malzemeler, double *alfa);
void boyca_uzama(char *isim, char *lab_sicil, char **malzemeler, double *alfa);
void isi_sigasi(char *isim, char *lab_sicil, char **malzemeler, double *rho, double *c);
void kutle_olcum(char *isim, char *lab_sicil, char **malzemeler, double *rho);
void sicaklik_degisimi(char *isim, char *lab_sicil, char **malzemeler, double *c);
void isi_miktari(char *isim, char *lab_sicil, char **malzemeler, double *c);
void enBuyukEnKucuk(double *sonuclar, int n, int *maxIndis, int *minIndis);

int main() {
    char isim[100];      // Kullanicinin adini tutar
    char lab_sicil[50];  // Sicil numarasini metin olarak tutar
    int deney_no;        // Menuden secilen deney numarasi
    int deneySayaci = 0; // Yapilan toplam deney sayisi

    // Malzemeler ve fiziksel ozellik dizileri
    char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    double c[8] = {900, 385, 450, 235, 129, 128, 523, 840};               // Ozisi (J/kg.C)
    double rho[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};  // Yogunluk (kg/m^3)
    double alfa[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6}; // Genlesme katsayisi (1/C)
    double k[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};                  // Isi iletim katsayisi (W/m.C)

    printf("Adinizi giriniz: ");
    scanf(" %[^\n]", isim); // Bosluklu isim alabilmek icin kullanildi

    printf("Laboratuvar sicil numaranizi giriniz: ");
    scanf(" %[^\n]", lab_sicil); // Sicil numarasini metin olarak alir
    while (getchar() != '\n');    // Tampondaki enter karakterini temizler

    // Kullanici 0 girene kadar menu surekli doner
    while (1) {
        printf("\n");
        printf("=============================================\n");
        printf("       LUTFEN YAPACAGINIZ DENEYI SECINIZ     \n");
        printf("=============================================\n");
        printf("  0. Cikis\n");
        printf("  1. Isi Miktari Deneyi\n");
        printf("  2. Sicaklik Degisimi Deneyi\n");
        printf("  3. Kutle Olcum Deneyi\n");
        printf("  4. Isi Sigasi Deneyi\n");
        printf("  5. Boyca Uzama Deneyi\n");
        printf("  6. Hacimce Genlesme Deneyi\n");
        printf("  7. Isi Iletimi Deneyi\n");
        printf("  8. Isitici Suresi Deneyi\n");
        printf("  9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("=============================================\n");

        deney_no = tamSayiAl("Seciminiz (0-9): "); // Hatali giris kontrolu ile secim alir

        // Secilen deneye gore ilgili fonksiyonu cagirir
        switch (deney_no) {
            case 1:
                isi_miktari(isim, lab_sicil, malzemeler, c);
                deneySayaci++;
                break;
            case 2:
                sicaklik_degisimi(isim, lab_sicil, malzemeler, c);
                deneySayaci++;
                break;
            case 3:
                kutle_olcum(isim, lab_sicil, malzemeler, rho);
                deneySayaci++;
                break;
            case 4:
                isi_sigasi(isim, lab_sicil, malzemeler, rho, c);
                deneySayaci++;
                break;
            case 5:
                boyca_uzama(isim, lab_sicil, malzemeler, alfa);
                deneySayaci++;
                break;
            case 6:
                hacimce_genlesme(isim, lab_sicil, malzemeler, alfa);
                deneySayaci++;
                break;
            case 7:
                isi_iletimi(isim, lab_sicil, malzemeler, k);
                deneySayaci++;
                break;
            case 8:
                isitici_suresi(isim, lab_sicil, malzemeler, c);
                deneySayaci++;
                break;
            case 9:
                isil_denge(isim, lab_sicil, malzemeler, c, C_SU);
                deneySayaci++;
                break;
            case 0:
                printf("Oturum sonlandirildi. Toplam %d deney gerceklestirildi.\n", deneySayaci);
                return 0; // Programi bitirir
            default:
                printf("Hatali bilgi girdiniz, tekrar deneyiniz.\n");
        }
    }
}

// Kullanicidan sadece ondalikli sayi alan fonksiyon (harf/birim girilirse uyarir)
double sayiAl(char *mesaj) {
    double deger;
    char sonKarakter;

    while (1) {
        printf("%s", mesaj);

        // Sayi okunabildiyse ve hemen ardindan Enter tusuna basildiysa kabul et
        if (scanf("%lf", &deger) == 1) {
            sonKarakter = getchar();
            if (sonKarakter == '\n') {
                return deger;
            }
        }

        // Hatali giris (harf veya "500 gr" gibi birim) varsa satirin geri kalanini temizle
        while (getchar() != '\n');
        printf("Hatali bilgi girdiniz, tekrar deneyiniz.\n");
    }
}

// Kullanicidan sadece tam sayi alan fonksiyon (menu secimi icin)
int tamSayiAl(char *mesaj) {
    int deger;
    char sonKarakter;

    while (1) {
        printf("%s", mesaj);

        // Tam sayi okunabildiyse ve hemen ardindan Enter tusuna basildiysa kabul et
        if (scanf("%d", &deger) == 1) {
            sonKarakter = getchar();
            if (sonKarakter == '\n') {
                return deger;
            }
        }

        // Hatali giris varsa tamponu temizle ve tekrar sor
        while (getchar() != '\n');
        printf("Hatali bilgi girdiniz, tekrar deneyiniz.\n");
    }
}

// Sonuclar dizisindeki en buyuk ve en kucuk degerin sirasini (indisini) bulur
void enBuyukEnKucuk(double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0; // Ilk elemani en buyuk kabul et
    *minIndis = 0; // Ilk elemani en kucuk kabul et

    for (int i = 1; i < n; i++) {
        if (*(sonuclar + *maxIndis) < *(sonuclar + i)) {
            *maxIndis = i; // Daha buyuk deger bulunursa guncelle
        }
        if (*(sonuclar + *minIndis) > *(sonuclar + i)) {
            *minIndis = i; // Daha kucuk deger bulunursa guncelle
        }
    }
}

// 1. Deney: Q = m * c * dT
void isi_miktari(char *isim, char *lab_sicil, char **malzemeler, double *c) {
    double m, d_T;

    m = sayiAl("Cismin kutlesini giriniz (kg): ");
    m = (m < 0) ? -m : m; // Kutle negatif girilirse pozitife cevir

    d_T = sayiAl("Cismin sicaklik degisimini giriniz (C): ");

    if (d_T < 0) {
        printf("Cisim isi verdi.\n");
    }

    // 8 malzeme icin bellekte yer ayirir
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return; // Bellek ayrilamazsa fonksiyondan cik

    printf("\n=============================================\n");
    printf("             ISI MIKTARI DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Kutle = %.2f kg | dT = %.2f C\n", m, d_T);
    printf("---------------------------------------------\n");

    // Her malzeme icin isi miktarini hesapla ve yazdir
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = m * (*(c + i)) * d_T;
        printf("%-12s : %.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar); // Ayrilan bellegi serbest birak
}

// 2. Deney: dT = Q / (m * c)
void sicaklik_degisimi(char *isim, char *lab_sicil, char **malzemeler, double *c) {
    double m, Q;

    m = sayiAl("Cismin kutlesini giriniz (kg): ");
    m = (m < 0) ? -m : m;

    // Sifira bolunme hatasini onlemek icin kontrol
    while (m == 0) {
        m = sayiAl("Kutle 0 olamaz, lutfen tekrar giriniz (kg): ");
        m = (m < 0) ? -m : m;
    }

    Q = sayiAl("Cismin isisini giriniz (J): ");

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("          SICAKLIK DEGISIMI DENEYI           \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Kutle = %.2f kg | Q = %.2f J\n", m, Q);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
        printf("%-12s : %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 3. Deney: m = V * rho
void kutle_olcum(char *isim, char *lab_sicil, char **malzemeler, double *rho) {
    double V;

    V = sayiAl("Cismin hacmini giriniz (m^3): ");
    V = (V < 0) ? -V : V; // Hacim negatif olamaz

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("             KUTLE OLCUM DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Hacim = %.2f m^3\n", V);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = V * (*(rho + i));
        printf("%-12s : %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 4. Deney: C = rho * V * c
void isi_sigasi(char *isim, char *lab_sicil, char **malzemeler, double *rho, double *c) {
    double V;

    V = sayiAl("Cismin hacmini giriniz (m^3): ");
    V = (V < 0) ? -V : V;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("              ISI SIGASI DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Hacim = %.2f m^3\n", V);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = *(rho + i) * V * (*(c + i));
        printf("%-12s : %.2f J/C\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f J/C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f J/C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 5. Deney: dL = L0 * alfa * dT
void boyca_uzama(char *isim, char *lab_sicil, char **malzemeler, double *alfa) {
    double L0, d_T;

    L0 = sayiAl("Cismin ilk uzunlugunu giriniz (m): ");
    L0 = (L0 < 0) ? -L0 : L0;

    d_T = sayiAl("Cismin sicaklik degisimini giriniz (C): ");

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("             BOYCA UZAMA DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Ilk uzunluk = %.6f m | Sicaklik degisimi = %.2f C\n", L0, d_T);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = L0 * (*(alfa + i)) * d_T * 1000.0; // Uzamayi mm cinsinden hesaplar
        double son_boy = L0 + (*(sonuclar + i) / 1000.0);    // Son boyu metre cinsinden bulur
        printf("%-12s : dL = %8.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), son_boy);
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 6. Deney: dV = V0 * 3 * alfa * dT
void hacimce_genlesme(char *isim, char *lab_sicil, char **malzemeler, double *alfa) {
    double V0, d_T;

    V0 = sayiAl("Cismin ilk hacmini giriniz (m^3): ");
    V0 = (V0 < 0) ? -V0 : V0;

    d_T = sayiAl("Cismin sicaklik degisimini giriniz (C): ");

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("           HACIMCE GENLESME DENEYI           \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Ilk hacim = %.2f m^3 | Sicaklik degisimi = %.2f C\n", V0, d_T);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = V0 * 3 * (*(alfa + i)) * d_T * 1000000.0; // Sonucu cm^3 cinsinden hesaplar
        printf("%-12s : %.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f cm^3)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f cm^3)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 7. Deney: P = k * A * (T1 - T2) / d
void isi_iletimi(char *isim, char *lab_sicil, char **malzemeler, double *k) {
    double A, d, T1, T2;

    A = sayiAl("Cismin alanini giriniz (m^2): ");
    A = (A < 0) ? -A : A;

    d = sayiAl("Cismin kalinligini giriniz (m): ");
    while (d == 0) { // Kalinlik paydada oldugu icin 0 olamaz
        d = sayiAl("Hata: Kalinlik sifir olamaz! Lutfen tekrar giriniz (m): ");
    }
    d = (d < 0) ? -d : d;

    T1 = sayiAl("Sicak tarafin sicakligini giriniz (T1, C): ");
    T2 = sayiAl("Soguk tarafin sicakligini giriniz (T2, C): ");

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("             ISI ILETIMI DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Alan = %.2f m^2 | Kalinlik = %.2f m | T1 = %.2f C | T2 = %.2f C\n", A, d, T1, T2);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = *(k + i) * A * (T1 - T2) / d;
        printf("%-12s : %.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 8. Deney: t = (m * c * dT) / P
void isitici_suresi(char *isim, char *lab_sicil, char **malzemeler, double *c) {
    double m, d_T, P;

    d_T = sayiAl("Cismin sicaklik artisini giriniz (C): ");
    while (d_T < 0) { // Isitma oldugu icin sicaklik artisi negatif olamaz
        d_T = sayiAl("Hatali deger girdiniz, lutfen tekrar giriniz (C): ");
    }

    m = sayiAl("Cismin kutlesini giriniz (kg): ");
    m = (m < 0) ? -m : m;

    P = sayiAl("Isiticinin gucunu giriniz (W): ");
    while (P == 0) { // Guc 0 olursa sifira bolunme hatasi olusur
        P = sayiAl("Guc 0 olamaz, lutfen tekrar giriniz (W): ");
    }
    P = (P < 0) ? -P : P;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("            ISITICI SURESI DENEYI            \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : Kutle = %.2f kg | Sicaklik artisi = %.2f C | Guc = %.2f W\n", m, d_T, P);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = m * (*(c + i)) * d_T / P / 60.0; // Saniyeyi dakikaya cevirir
        printf("%-12s : %.2f dk\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f dk)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f dk)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}

// 9. Deney: T_denge = (m1*c1*T1 + m2*c_su*T2) / (m1*c1 + m2*c_su)
void isil_denge(char *isim, char *lab_sicil, char **malzemeler, double *c, double c_su) {
    double T1, m1, T2, m2;

    T1 = sayiAl("Ilk cismin sicakligini giriniz (C): ");

    m1 = sayiAl("Ilk cismin kutlesini giriniz (kg): ");
    m1 = (m1 < 0) ? -m1 : m1;

    T2 = sayiAl("Ikinci cismin (suyun) sicakligini giriniz (C): ");

    m2 = sayiAl("Suyun kutlesini giriniz (kg): ");
    m2 = (m2 < 0) ? -m2 : m2;

    // Iki kutle de 0 olursa payda 0 olacagi icin tekrar sorar
    while (m1 == 0 && m2 == 0) {
        printf("Hata: Iki kutle ayni anda sifir olamaz! Lutfen kutleleri tekrar giriniz.\n");
        m1 = sayiAl("Birinci cismin kutlesini giriniz (kg): ");
        m1 = (m1 < 0) ? -m1 : m1;

        m2 = sayiAl("Suyun kutlesini giriniz (kg): ");
        m2 = (m2 < 0) ? -m2 : m2;
    }

    // Isi alisverisinin yonunu belirler
    if (T1 > T2) {
        printf("Yorum        : Malzeme isi verdi, su isi aldi.\n");
    } else if (T1 < T2) {
        printf("Yorum        : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum        : Isi alisverisi olmadi.\n");
    }

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("\n=============================================\n");
    printf("              ISIL DENGE DENEYI              \n");
    printf("=============================================\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", lab_sicil);
    printf("Girdiler : m1 = %.2f kg | m2 = %.2f kg | T1 = %.2f C | T2 = %.2f C\n", m1, m2, T1, T2);
    printf("---------------------------------------------\n");

    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = (m1 * (*(c + i)) * T1 + m2 * c_su * T2) / (m1 * (*(c + i)) + m2 * c_su);
        printf("%-12s : %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("---------------------------------------------\n");
    printf("En Yuksek    : %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk     : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("=============================================\n\n");

    free(sonuclar);
}
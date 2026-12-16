#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C_SU 4186.0

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;

    for(int i = 1; i < n; i++) {
        if(*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if(*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void deney1_isiMiktari(const char * const *malzemeler, const double *c,const char *ad, const char *sicil){
double m,dT;
printf("\nKutle giriniz (kg): ");
scanf("%lf", &m);
printf("Sicaklik degisimi giriniz (C): ");
scanf("%lf", &dT);

m = (m < 0) ? -m : m;

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
    printf("Bellek ayrilamadi!\n");
    return;
}
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n",ad );
printf("Sicil No: %s\n", sicil);
printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
printf("----------------------------------------\n");
for(int i = 0; i < 8; i++) {
    *(sonuclar + i) = m * (*(c + i)) * dT;
     printf("%-10s : Q = %.2f J", *(malzemeler + i), *(sonuclar + i));

    if(dT < 0) {
        printf(" - cisim isi verdi");
    } else if(dT > 0) {
        printf(" - cisim isi aldi");
    }
    printf("\n");
  }
int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f J)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f J)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

void deney2_sicaklikDegisimi(const char * const *malzemeler,const double *c, const char *ad , const char *sicil){
double Q,m;
printf("\nVerilen isiyi giriniz (J): ");
scanf("%lf", &Q);
do {
    printf("Kutleyi giriniz (kg): ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;
    if(m == 0) {
        printf("Uyari: Kutle 0 olamaz, tekrar girin.\n");
    }
} while(m == 0);

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
    printf("Bellek ayrilamadi!\n");
    return;
}
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
printf("----------------------------------------\n");
for(int i = 0; i < 8; i++) {
    *(sonuclar + i) = Q / (m * (*(c + i)));
    printf("%-10s : dT = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
}
int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f C)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk : %s (%.2f C)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

void deney3_kutleOlcum(const char * const *malzemeler,const double *ozkutle,const char *ad, const char *sicil){

double v;
printf("\nNumune hacmini giriniz (m^3): ");
scanf("%lf", &v);

v = (v < 0) ? -v : v;

double *sonuclar = (double *)malloc(8 * sizeof(double));
    if(sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;

}
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 3 : Kutle Olcumu (V = %.2f m^3)\n", v);
printf("----------------------------------------\n");

for(int i = 0; i < 8; i++) {
    *(sonuclar + i) = (*(ozkutle + i)) * v;
    printf("%-10s : m = %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
}

int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f kg)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f kg)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);

}

void deney4_isi_sigasi(const char *const *malzemeler, const double *ozkutle,const double *ozgul_isi, const char *ad, const char *sicil){

double hacim;
printf("\nHacmi giriniz (m^3): ");
scanf("%lf", &hacim);
hacim = (hacim < 0) ? -hacim : hacim;

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
    printf("Bellek ayrilamadi!\n");
    return;
}

printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 4 : Isi Sigasi (v = %.2f m^3)\n", hacim);
printf("----------------------------------------\n");

for(int i = 0; i < 8; i++) {
    double m = (*(ozkutle + i)) * hacim; // once kutleyi buluyoruz
    *(sonuclar + i) = m * (*(ozgul_isi + i));
    printf("%-10s : C = %.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
}

int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f J/K)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f J/K)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);

}

void deney5_boyca_uzama(const char * const *malzemeler, const double *uzama_katsayi,const char *ad, const char *sicil){

double b0, dt;
printf("\nIlk boyu giriniz (m): ");
scanf("%lf", &b0);

b0 = (b0 < 0) ? -b0 : b0;

printf("Sicaklik degisimini giriniz (C): ");
scanf("%lf", &dt);

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
    printf("Bellek ayrilamadi!\n");
    return;
}
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", b0, dt);
printf("----------------------------------------\n");

for(int i = 0; i < 8; i++) {
    double uzama_m = b0 * (*(uzama_katsayi + i)) * dt;
    double uzama_mm = uzama_m * 1000.0;
    double yeni_boy = b0 + uzama_m;

        *(sonuclar + i) = uzama_mm;
        printf("%-10s : dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), uzama_mm, yeni_boy);
    }

int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f mm)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f mm)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);
}

void deney6_hacimce_genlesme(const char * const *malzemeler,const double *uzama_katsayi, const char *ad, const char *sicil ){
double v0, dt;
    printf("\nIlk hacmi giriniz (m^3): ");
    scanf("%lf", &v0);
    v0 = (v0 < 0) ? -v0 : v0;
    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", &dt);
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if(sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
        }
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 6 : Hacimce Genlesme (V0 = %.2f m^3, dT = %.2f C)\n", v0, dt);
printf("----------------------------------------\n");

for(int i = 0; i < 8; i++) {
    double dV = v0 * (3.0 * (*(uzama_katsayi + i))) * dt;
    *(sonuclar + i) = dV * 1000000.0; // cm^3 cevrimi
    printf("%-10s : dV = %.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
}

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("\nEn yuksek: %s (%.2f cm^3)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk : %s (%.2f cm^3)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);

}

void deney7_isi_iletimi(const char * const *malzemeler, const double *k,const char *ad, const char *sicil){

double A ,d,sicakTaraf,sogukTaraf ;
printf("\nlevha alani giriniz(m^2) :");
scanf("%lf",&A);
A = (A<0)?-A : A;
do{
    printf("\nlevha kalinligi gir (m)");
    scanf("%lf",&d);
    d = (d<0)? -d : d;
    if( d==0){
        printf("uyari : kalinlik 0 olamaz\n");

  }
}while( d==0 );

printf("sicak tarafin sicakligi  (C)");
scanf("%lf",&sicakTaraf);
printf("soguk taraf sicakigi (C)");
scanf("%lf",&sogukTaraf);

double *sonuclar = (double*)malloc(8 * sizeof(double));
if(sonuclar== NULL){
printf("Belllek ayrilmadi\n");
return;
}
printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.2f m, sicakTaraf = %.2f C, sogukTaraf = %.2f C)\n", A, d, sicakTaraf, sogukTaraf);
printf("----------------------------------------\n");

for(int i=0; i<8;i++){
*(sonuclar + i) = ((*(k + i)) * A * (sicakTaraf - sogukTaraf)) / d ;
printf("%-10s : P = %.2f W\n",*(malzemeler + i), *(sonuclar + i));



}
int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f W)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f W)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);

}

void deney8_isitici_suresi(const char * const *malzemeler, const double *c,const char *ad, const char *sicil){
double m, dt, P;
printf("\nCismin kutlesini giriniz (kg): ");
scanf("%lf", &m);
m = (m < 0) ? -m : m;
do {
    printf("Istenen sicaklik artisini giriniz (C): ");
    scanf("%lf", &dt);
    if(dt < 0) {
        printf("Uyari:dt negatif olamaz! Tekrar girin.\n");
    }
} while(dt < 0);

do {
    printf("Isitici gucunu giriniz (W): ");
    scanf("%lf", &P);
    P = (P < 0) ? -P : P;
    if(P == 0) {
        printf("Uyari: Guc 0 olamaz, tekrar girin.\n");
    }
} while(P == 0);

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
    printf("Bellek ayrilamadi!\n");
    return;
}

printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dt, P);
printf("----------------------------------------\n");

for(int i =0; i<8 ; i++){
    *(sonuclar +i) = (m * (*(c + i)) * dt)/P;
    int sn = (int)(*(sonuclar + i));
    int dk = sn / 60;
    int kalan_sn = sn % 60;

    printf("%-10s : t = %.2f s (%d:%02d dk:sn)\n", *(malzemeler + i), *(sonuclar + i), dk, kalan_sn);

}
int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f s)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f s)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);
}

void deney9_isil_denge(const char * const *malzemeler, const double *c, const char *ad, const char *sicil){

double m1, T1, m2, T2;

do {
printf("\nMalzeme kutlesi m1 (kg): ");
scanf("%lf", &m1);
m1 = (m1 < 0) ? -m1 : m1;

printf("Suyun kutlesi m2 (kg): ");
scanf("%lf", &m2);
m2 = (m2 < 0) ? -m2 : m2;

if(m1 == 0 && m2 == 0) {
    printf("Uyari: m1 ve m2 ayni anda 0 olamaz, tekrar girin.\n");
}
} while(m1 == 0 && m2 == 0);

printf("Malzeme ilk sicakligi T1 (C): ");
scanf("%lf", &T1);
printf("Suyun ilk sicakligi T2 (C): ");
scanf("%lf", &T2);

double *sonuclar = (double *)malloc(8 * sizeof(double));
if(sonuclar == NULL) {
printf("Bellek ayrilamadi!\n");
return;
}

printf("\n----------------------------------------\n");
printf("DENEY TUTANAGI\n");
printf("Muhendis: %s\n", ad);
printf("Sicil No: %s\n", sicil);
printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
printf("----------------------------------------\n");

for(int i = 0; i < 8; i++) {
    double pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
    double payda = (m1 * (*(c + i))) + (m2 * C_SU);
    *(sonuclar + i) = pay / payda;

    printf("%-10s : T_son = %.2f C", *(malzemeler + i), *(sonuclar + i));

    if(T1 > T2) {
        printf(" (malzeme isi verdi, su isi aldi)");
    } else if(T1 < T2) {
            printf(" (su isi verdi, malzeme isi aldi)");
    } else {
        printf(" (isi alisverisi olmadi)");
    }
    printf("\n");
}

int maxI, minI;
enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
printf("\nEn yuksek: %s (%.2f C)\n", *(malzemeler + maxI), *(sonuclar + maxI));
printf("En dusuk : %s (%.2f C)\n", *(malzemeler + minI), *(sonuclar + minI));

free(sonuclar);



}
int main()
{
    const char *malzemeler[8]={
    "aliminyum","bakir","demir","gumus",
    "altin","kursun","titanyum","cam"
};
// Ozgul isi c (J/kg.K)
const double ozgul_isi[8]={
900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
};
// Ozkutle rho (kg/m^3)
const double ozkutle[8] = {
    2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
};

// Boyca uzama katsayisi a (1/K) -> 23e-6 demek 23 * 10^-6 demektir
const double uzama_katsayisi[8] = {
    23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
};

// Isi iletkenligi k (W/m.K)
const double isi_iletkenligi[8] = {
    237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
};



char muhendisAdi[100];
char sicilNo[50];
int secim ;
int yapilan_deney = 0;
printf("Muhendis Adi Soyadi: ");
fgets(muhendisAdi, sizeof(muhendisAdi), stdin);
*(muhendisAdi + strcspn(muhendisAdi, "\n")) = '\0'; // Pointer ile '\n' temizleme

printf("Laboratuvar Sicil No: ");
fgets(sicilNo, sizeof(sicilNo), stdin);
*(sicilNo + strcspn(sicilNo, "\n")) = '\0';




while(1) {
printf("\n--- DENEY MENUSU ---\n");
printf("1. Isi Miktari Deneyi\n");
printf("2. Sicaklik Degisimi Deneyi\n");
printf("3. Kutle Olcum Deneyi\n");
printf("4. Isi Sigasi Deneyi\n");
printf("5. Boyca Uzama Deneyi\n");
printf("6. Hacimce Genlesme Deneyi\n");
printf("7. Isi Iletimi Deneyi\n");
printf("8. Isitici Suresi Deneyi\n");
printf("9. Isil Denge (Kalorimetre) Deneyi\n");
printf("0. Cikis\n");
printf("Seciminiz: ");
scanf("%d", &secim);

if(secim == 0) {
    printf("Oturum kapatildi.\n");
    break;
}

switch(secim){
case 1:
    deney1_isiMiktari(malzemeler,ozgul_isi,muhendisAdi,sicilNo);
    break;
case 2:
    deney2_sicaklikDegisimi(malzemeler, ozgul_isi, muhendisAdi, sicilNo);
    break;
case 3:
    deney3_kutleOlcum(malzemeler, ozkutle, muhendisAdi, sicilNo);
    break;
case 4:
    deney4_isi_sigasi(malzemeler, ozkutle, ozgul_isi, muhendisAdi, sicilNo);
    break;
case 5:
    deney5_boyca_uzama(malzemeler,uzama_katsayisi,muhendisAdi,sicilNo);
    break;
case 6 :
    deney6_hacimce_genlesme(malzemeler,uzama_katsayisi,muhendisAdi,sicilNo);
    break;
case 7 :
    deney7_isi_iletimi(malzemeler,isi_iletkenligi,muhendisAdi,sicilNo);
    break;
case 8 :
    deney8_isitici_suresi(malzemeler,ozgul_isi,muhendisAdi,sicilNo);
    break;
case 9 :
    deney9_isil_denge(malzemeler,ozgul_isi,muhendisAdi,sicilNo);
    break;
}

}
    return 0;

}

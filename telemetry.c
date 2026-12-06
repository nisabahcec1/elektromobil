#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

static float hiz = 0.0f;
static int batarya = 0;
static float motor_sicaklik = 0.0f;
static float batarya_sicaklik = 0.0f;

static float hizlanma_kayitlari[MAX_KAYIT];
static float yavaslama_kayitlari[MAX_KAYIT];
static float rejen_kayitlari[MAX_KAYIT];
static int hizlanma_sayac = 0;
static int yavaslama_sayac = 0;
static int rejen_sayac = 0;



static float rastgele_deger(int min10, int max10) {
    return (rand() % (max10 - min10 + 1) + min10) / 10.0f;
}

static void sicaklik_kontrol(void) {
    if (motor_sicaklik < ORTAM_SICAKLIK) motor_sicaklik = ORTAM_SICAKLIK;
    if (batarya_sicaklik < ORTAM_SICAKLIK) batarya_sicaklik = ORTAM_SICAKLIK;

    if (motor_sicaklik > MOTOR_KRITIK || batarya_sicaklik > BATARYA_KRITIK) {
        printf("KRİTİK HATA: Aşırı Isınma! Sistem acil kapatılıyor.\n");
        exit(1);
    }
}

static float ortalama_hesapla(float dizi[], int adet) {
    float toplam = 0.0f;
    if (adet == 0) return 0.0f;          // sıfıra bölmeyi engeller //
    for (int i = 0; i < adet; i++) toplam += dizi[i];
    return toplam / adet;
}

static void istatistik_yazdir(void) {
    printf("--- SÜRÜŞ İSTATİSTİKLERİ ---\n");
    printf("Gaza Basma Sayısı: %d (Ortalama Artış: %.2f km/s)\n",
           hizlanma_sayac, ortalama_hesapla(hizlanma_kayitlari, hizlanma_sayac));
    printf("Frene Basma Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n",
           yavaslama_sayac, ortalama_hesapla(yavaslama_kayitlari, yavaslama_sayac));
    printf("Rejeneratif Frenleme Sayısı: %d (Ortalama Düşüş: %.2f km/s)\n",
           rejen_sayac, ortalama_hesapla(rejen_kayitlari, rejen_sayac));
    printf("-----------------------\n");
}



void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj) {
    hiz = 0.0f;
    batarya = baslangic_sarj;
    motor_sicaklik = baslangic_sicaklik;
    batarya_sicaklik = baslangic_sicaklik;
}

void gaza_bas(void) {
    if (batarya < 2) {                   
        batarya = 0;
        printf("[UYARI] Batarya Tükendi! Araç hareket edemiyor.\n");
        return;
    }

    float artis = rastgele_deger(20, 100);  
    hiz += artis;
    if (hiz > MAX_HIZ) hiz = MAX_HIZ;

    batarya -= 2;
    motor_sicaklik += 5.0f;
    batarya_sicaklik += 2.0f;

    if (hizlanma_sayac < MAX_KAYIT)
        hizlanma_kayitlari[hizlanma_sayac++] = artis;

    printf("[BİLGİ] Gaza basıldı. Araç %.1f km/s hızlandı. Motor: %.1f°C, Batarya: %.1f°C\n",
           artis, motor_sicaklik, batarya_sicaklik);
    sicaklik_kontrol();
}

void frene_bas(void) {
    if (hiz <= 0.0f) {
        printf("[UYARI] Araç zaten duruyor!\n");
        return;
    }

    float azalis = rastgele_deger(50, 150);  
    hiz -= azalis;
    if (hiz < 0.0f) hiz = 0.0f;

    motor_sicaklik -= 3.0f;
    batarya_sicaklik -= 1.0f;

    if (yavaslama_sayac < MAX_KAYIT)
        yavaslama_kayitlari[yavaslama_sayac++] = azalis;

    printf("[BİLGİ] Frene basıldı. Araç %.1f km/s yavaşladı. Motor: %.1f°C, Batarya: %.1f°C\n",
           azalis, motor_sicaklik, batarya_sicaklik);
    sicaklik_kontrol();
}

void rejen_fren(void) {
    if (hiz <= 0.0f) {
        printf("[UYARI] Araç duruyor, rejeneratif fren yapılamaz!\n");
        return;
    }

    float azalis = rastgele_deger(20, 100);  
    hiz -= azalis;
    if (hiz < 0.0f) hiz = 0.0f;

    batarya += 1;
    if (batarya > 100) batarya = 100;

    motor_sicaklik -= 2.0f;
    batarya_sicaklik += 1.0f;

    if (rejen_sayac < MAX_KAYIT)
        rejen_kayitlari[rejen_sayac++] = azalis;

    printf("[BİLGİ] Rejeneratif fren devrede. Araç %.1f km/s yavaşladı. Batarya şarj oluyor.\n",
           azalis);
    sicaklik_kontrol();
}

void telemetri_ve_istatistik_yazdir(void) {
    printf("--- ANLIK TELEMETRİ ---\n");
    printf("Güncel Hız: %.1f km/s\n", hiz);
    printf("Batarya: %%%d\n", batarya);
    printf("Motor Sıcaklığı: %.1f °C\n", motor_sicaklik);
    printf("Batarya Sıcaklığı: %.1f °C\n", batarya_sicaklik);
    printf("-----------------------\n");
    istatistik_yazdir();
}

void sistemi_kapat(void) {
    printf("[BİLGİ] Sistem kapatılıyor... Son Sürüş İstatistikleri:\n");
    istatistik_yazdir();
    printf("[BİLGİ] Motor güvenli bir şekilde kapatıldı. İyi günler!\n");
}
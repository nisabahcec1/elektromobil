#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

int main(void) {
    float batarya_sicakligi;
    int sarj_yuzdesi;
    char kapi_durumu;
    int fren_pedali;
    int secim;
    int c;

    srand(time(NULL));

    // HAFTA 1: START-UP KONTROLÜ //
    printf("--- ELEKTROMOBİL GÜVENLİK KONTROLÜ ---\n");

    printf("Batarya Sıcaklığı (°C): ");
    if (scanf("%f", &batarya_sicakligi) != 1) {
        printf("\nSONUÇ: HATA: Geçersiz sıcaklık girişi!\n");
        return 1;
    }
    if (batarya_sicakligi < -100 || batarya_sicakligi > 200) {
        printf("\nSONUÇ: HATA: Mantıksız sıcaklık değeri (%.1f°C). Lütfen sensör verilerini kontrol edin.\n",
               batarya_sicakligi);
        return 1;
    }

    printf("Şarj Yüzdesi (%%): ");
    if (scanf("%d", &sarj_yuzdesi) != 1) {
        printf("\nSONUÇ: HATA: Geçersiz şarj girişi!\n");
        return 1;
    }
    if (sarj_yuzdesi < 0 || sarj_yuzdesi > 100) {
        printf("\nSONUÇ: HATA: İmkansız şarj seviyesi (%%%d). Lütfen sensör verilerini kontrol edin.\n",
               sarj_yuzdesi);
        return 1;
    }

    printf("Kapı Durumu (A/K): ");
    scanf(" %c", &kapi_durumu);
    if (kapi_durumu != 'A' && kapi_durumu != 'K') {
        printf("\nSONUÇ: HATA: Geçersiz kapı durumu ('%c'). Sadece 'A' veya 'K' giriniz.\n", kapi_durumu);
        return 1;
    }

    printf("Fren Pedalı (1:Basılı, 0:Değil): ");
    if (scanf("%d", &fren_pedali) != 1 || (fren_pedali != 0 && fren_pedali != 1)) {
        printf("\nSONUÇ: HATA: Fren pedalı için sadece 1 veya 0 giriniz.\n");
        return 1;
    }

    printf("\nSONUÇ: ");
    if (batarya_sicakligi > 60) {
        printf("KRİTİK HATA: Motor Aşırı Isındı! Sürüş Engellendi.\n");
        return 1;
    } else if (sarj_yuzdesi < 10) {
        printf("UYARI: Batarya Kritik Seviyede! Sürüş Başlatılamaz.\n");
        return 1;
    } else if (kapi_durumu == 'A') {
        printf("HATA: Kapılar Açık! Lütfen Kapatınız.\n");
        return 1;
    } else if (fren_pedali == 0) {
        printf("BİLGİ: Güvenlik için frene basarak tekrar deneyin.\n");
        return 1;
    }

    printf("BAŞARILI: SİSTEM HAZIR. MOTOR BAŞLATILIYOR...\n");

    // HAFTA 2: SÜRÜŞ SİMÜLASYONU //
    sistemi_kur(batarya_sicakligi, sarj_yuzdesi);

    while (1) {
        printf("\n--- TUFAN ELEKTROMOBİL SÜRÜŞ SİMÜLASYONU ---\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme Yap\n");
        printf("4. Anlık Telemetri ve İstatistikleri Oku\n");
        printf("5. Sistemi Kapat\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            
            while ((c = getchar()) != '\n' && c != EOF);
            printf("[HATA] Lütfen 1-5 arası bir sayı giriniz.\n");
            continue;
        }

        switch (secim) {
            case 1: gaza_bas(); break;
            case 2: frene_bas(); break;
            case 3: rejen_fren(); break;
            case 4: telemetri_ve_istatistik_yazdir(); break;
            case 5: sistemi_kapat(); return 0;
            default: printf("[HATA] Geçersiz seçim. 1-5 arası giriniz.\n");
        }
    }

    return 0;
}
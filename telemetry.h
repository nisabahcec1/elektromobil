#ifndef TELEMETRY_H
#define TELEMETRY_H

#define MAX_KAYIT 100
#define MAX_HIZ 70.0f
#define ORTAM_SICAKLIK 20.0f
#define MOTOR_KRITIK 90.0f
#define BATARYA_KRITIK 70.0f

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj);
void gaza_bas(void);
void frene_bas(void);
void rejen_fren(void);
void telemetri_ve_istatistik_yazdir(void);
void sistemi_kapat(void);

#endif
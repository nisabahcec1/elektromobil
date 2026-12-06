# Hafta 2: Elektromobil Sürüş ve Telemetri Simülasyonu

C dilinde yazılmış, terminal üzerinde çalışan bir elektromobil sürüş simülasyonu. Araç önce güvenlik kontrolünden (Start-Up) geçer, ardından kullanıcıdan sürüş komutları alarak hız, batarya ve sıcaklık verilerini anlık olarak günceller. Yapılan her işlem dizilerde saklanır ve sürüş istatistikleri olarak sunulur.

## Dosya Yapısı

| Dosya | Görevi |
|-------|--------|
| `telemetry.h` | Fonksiyon prototipleri ve sabitler (`MAX_KAYIT`, `MAX_HIZ`, sıcaklık sınırları) |
| `telemetry.c` | Aracın anlık durumu, kayıt dizileri ve tüm telemetri fonksiyonları |
| `main.c` | Start-Up güvenlik kontrolü ve ana menü döngüsü |
| `Rapor.pdf` | Kod açıklama raporu |

## Derleme ve Çalıştırma

```bash
gcc main.c telemetry.c -o simulasyon
./simulasyon
```

## Menü Seçenekleri

| Seçenek | İşlem | Etki |
|---------|-------|------|
| 1 | Gaza Bas | Hız +2.0–10.0 km/s, Batarya −%2, Motor +5°C, Batarya +2°C |
| 2 | Frene Bas | Hız −5.0–15.0 km/s, Motor −3°C, Batarya −1°C |
| 3 | Rejeneratif Frenleme | Hız −2.0–10.0 km/s, Batarya +%1, Motor −2°C, Batarya +1°C |
| 4 | Telemetri ve İstatistikler | Anlık veriler ve ortalama değerler |
| 5 | Sistemi Kapat | Son istatistikleri yazdırır ve programı sonlandırır |

## Sınır Durumlar

- **Maksimum hız:** Hız 70.0 km/s'yi aşamaz.
- **Negatif hız:** Araç dururken frene basılırsa uyarı verilir, hız 0.0'ın altına düşmez.
- **Batarya:** %100'ü aşmaz. Batarya yetersizse "Batarya Tükendi" uyarısı verilir ve araç hareket etmez.
- **Aşırı ısınma:** Motor 90°C'yi veya batarya 70°C'yi aşarsa program acil kapanır.
- **Aşırı soğuma:** Sıcaklıklar ortam sıcaklığının (20°C) altına inmez.
- **Hatalı giriş:** Menüde harf girilirse buffer temizlenir, program sonsuz döngüye girmez.
- **Dizi sınırı:** 100 kayıttan sonra yeni kayıt tutulmaz, program çökmez.

## Tasarım Kuralları

- Global değişken kullanılmamıştır. Araç durumu `telemetry.c` içinde `static` değişkenlerle kapsüllenmiştir.
- Pointer tanımlanmamıştır.
- Rastgele değerler `srand(time(NULL))` ile üretilir.

## Örnek Çıktı

```
--- ELEKTROMOBİL GÜVENLİK KONTROLÜ ---
Batarya Sıcaklığı (°C): 35
Şarj Yüzdesi (%): 85
Kapı Durumu (A/K): K
Fren Pedalı (1:Basılı, 0:Değil): 1

SONUÇ: BAŞARILI: SİSTEM HAZIR. MOTOR BAŞLATILIYOR...

--- TUFAN ELEKTROMOBİL SÜRÜŞ SİMÜLASYONU ---
1. Gaza Bas
2. Frene Bas
3. Rejeneratif Frenleme Yap
4. Anlık Telemetri ve İstatistikleri Oku
5. Sistemi Kapat
Seçiminiz: 1
[BİLGİ] Gaza basıldı. Araç 5.4 km/s hızlandı. Motor: 40.0°C, Batarya: 37.0°C
```
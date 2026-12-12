# Hafta 4 - Timer1 PWM, Harici Kesme (INT0) ve ADC

## Proje Özeti

ATmega328P (Arduino Uno) üzerinde donanım register'ları kullanılarak Timer1 Fast PWM, harici kesme (E-Stop) ve ADC potansiyometre okuma uygulamaları yapılmıştır.

## Görev 1 - Number of 1 Bits

* Pozitif bir tam sayının ikilik tabandaki `1` bitleri `&` (AND) ve `>>` (sağa kaydırma) operatörleri ile sayılmıştır.

* **Test:** `n = 11` (`1011`) için sonuç `3` olarak doğrulanmıştır.

## Görev 2 - Timer1 ile 8-Bit Fast PWM

* D9 (`PB1 / OC1A`) pinine dirençli LED bağlanarak 8-bit Fast PWM (Mode 5) ayarlanmıştır.

* `OCR1A` değeri `0–255` arasında değiştirilerek LED'e nefes alma efekti verilmiştir.

### Registerlar

* **`DDRB` (Bit 1):** D9 pinini çıkış yapar.

* **`TCCR1A` (`COM1A1 = 1`, `WGM10 = 1`):** `OC1A` PWM çıkışını ve 8-bit Fast PWM modunu açar.

* **`TCCR1B` (`WGM12 = 1`, `CS11 = 1`):** Modu tamamlar, prescaler değerini `8` yapar.

* **`OCR1A` (0–255):** Görev döngüsünü (duty cycle) belirler.

### Hesaplamalar

* **PWM Frekansı:** $\frac{16.000.000}{8 \times 256} = 7812.5\text{ Hz}$

* **Duty Cycle (`OCR1A = 64`):** $\left(\frac{64}{255}\right) \times 100 \approx \%25.1$

## Görev 3 - INT0 ile E-Stop

* D2 (`PD2`) ile GND arasına buton bağlanıp dahili pull-up açılmıştır.

* Düşen kenar kesmesinde (`ISR`) yalnızca `volatile` bayrak güncellenmiştir.

* `loop()` bayrağı görünce `OCR1A = 0` yapıp `"E-STOP"` yazdırmış ve sistemi kilitlemiştir.

### Registerlar

* **`EICRA` (`ISC01 = 1`, `ISC00 = 0`):** Düşen kenar tetiklemesi.

* **`EIMSK` (`INT0 = 1`):** INT0 kesmesini açar.

* **`sei()`:** Genel kesme iznini açar.

## Görev 4 - ADC ve Potansiyometre

* A0 (`PC0`) pinindeki potansiyometreden `0–1023` arası değer okunmuştur.

* Değer `val >> 2` ile `0–255` aralığına çevrilip `OCR1A`'ya yazılmış, Seri Monitör'e bastırılmış ve E-Stop korunmuştur.

### Registerlar

* **`ADMUX` (`REFS0 = 1`, `MUX3:0 = 0000`):** 5V referans, A0 kanalı.

* **`ADCSRA` (`ADEN = 1`, `ADPS2:0 = 111`):** ADC açık, prescaler = 128.

* **`ADSC` / `ADC`:** Çevrimi başlatır (`0` olunca biter) ve 10-bit sonucu tutar.

## Elektronik Sorular

### 1. Gerçek bir DC motoru neden Arduino pininden doğrudan süremeyiz?

Arduino pinleri en fazla $20\text{–}40\text{ mA}$ akım verebilir. Motor yüksek akım çektiği için pini yakar.

### 2. Motoru sürmek için pin ile motor arasına ne koyardık?

MOSFET veya motor sürücü entegresi (L298N vb.) koyardık.

### 3. Flyback diyot ne işe yarar?

Motor durduğunda oluşan ters gerilimi (back-EMF) sönümleyerek devreyi korur.

### 4. Optokuplör ne işe yarar?

İki devre arasında fiziksel bağlantı olmadan ışıkla sinyal aktararak elektriksel izolasyon sağlar.

## Wokwi Bağlantıları

* **Görev 2 - Timer1 PWM:** https://wokwi.com/projects/483154850421037057

* **Görev 3 - INT0 E-Stop:** https://wokwi.com/projects/483156801764496385

* **Görev 4 - ADC ve Potansiyometre:** https://wokwi.com/projects/483157548203867137
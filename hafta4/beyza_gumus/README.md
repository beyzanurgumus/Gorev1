# 4. HAFTA GÖREVİ: Timer/PWM, Kesme (INT0) ve ADC



## Görev 2: 
- https://wokwi.com/projects/483196859117461505
### OCR1A = 64 iken duty yüzde kaç? 
- %25

## Görev 3: 
- https://wokwi.com/projects/483199088235398145
### Bayrak neden volatile olmalı? ISR içinde neden uzun işlem yapılmaz? 
- ISR değişkeni arka planda değiştirdiğinde loop eski değeri okumasın, her seferinde en güncel değerini görsün diye kullanılır.
- Kesme çalışırken sistem diğer her şeyi bekletir. Uzun işlem yapılırsa yeni gelen kesmeler kaçar ve program kilitlenir.

## Görev 4:
- https://wokwi.com/projects/483200825782928385

## Sorular ve Cevaplar
### 1.	LED'i PWM ile Arduino pininden sürdük. Gerçek bir DC motoru neden doğrudan pinden süremeyiz? 
- Ardunio pininden sadece 5V ve çok az akım çıkabilir, DC motor dönebilmek için çok daha fazla akım ve voltaj istediğinden pini yakabiliriz.
### 2.	Motoru sürmek için pin ile motor arasına ne koyardık ve PWM sinyali nereye girerdi? 
- Araya MOSFET koyardık. Motorun gücü harici kaynaktan gelir, ardunio anahtarlama yapar.
### 3.	Motor gibi endüktif bir yükte flyback diyot ne işe yarar? 
- Motorun içindeki bobinler enerji kesildiği anda depoladıkları manyetik enetjiyi boşaltmak ister ve devreye ters yönde yüksek bir voltaj gönderir.Motora ters paralel bağlanan flyback diyot, bu ters akımın Arduino'ya veya MOSFET'e geri dönüp onları yakmasını engeller ve akımı kendi üzerinden motor bobinine geri döndürerek güvenli şekilde sönümlenmesini sağlar.
### 4.	Optokuplör ne işe yarar? E-Stop devresinde nerede işimize yarar? 
- Optokuplör iki devreyi kablo teması olmadan içerideki ışıkla birbirinden ayırıp sinyali karşıya aktarır. E-Stop devresinde motor/güç hattındaki yüksek voltajın veya elektriksel parazitin kontrol kartına sıçrayıp Arduino'yu yakmasını önlemek için kullanılır.


# Hafta 4 - Timer/PWM, Kesme (INT0) ve ADC

İsim Soyisim: Ebrar Bayka

Bu hafta pinMode, digitalWrite, analogWrite, analogRead ve attachInterrupt kullanmadan her şeyi register ile yaptım. Sadece delay() ve Serial.print() kullandım. Timer0'a dokunmadım, Timer1 ile çalıştım.

## Ne yaptım

Görev 1: Bir sayının ikilik yazılışında kaç tane 1 olduğunu bulan C kodunu yazdım. `&` ve `>>` kullandım.

Görev 2: D9'a bağladığım LED'i Timer1 ile Fast PWM kullanarak yaktım. OCR1A'yı 0'dan 255'e, sonra tekrar 0'a getirerek LED'in nefes almasını sağladım.

Görev 3: Butonu D2'ye bağladım ve INT0 kesmesini düşen kenarda tetiklenecek şekilde ayarladım. ISR'de sadece bir bayrak set ediyorum. loop() bayrağı görünce OCR1A'yı 0 yapıp "E-STOP" yazdırıyor ve program kilitleniyor.

Görev 4: Potansiyometreyi A0'a bağladım ve ADC'yi register ile okudum. Okunan değeri 4'e bölüp OCR1A'ya yazdım, böylece pot LED'in parlaklığını ayarlıyor. E-Stop yine çalışıyor ve değeri Serial'e yazdırıyorum.

## Nerede takıldım

Görev 2'de LED'in artı bacağını yanlışlıkla D10'a bağlamışım. D9'a bağlamam gerekiyormuş. Bağlantı kısmında biraz zorlandım.

E-Stop kısmında butona basınca program durmadı. Kodu yanlış yazmışım. Stop kontrolünü başa yazmıştım, sona yazmam gerekiyormuş. Düzelttim ve çalıştı. Burada zorlandım.

Görev 4'te Arduino'yu ve devreyi kurarken çok zorlandım.

## Nasıl çalışır

PWM: Pin çok hızlı şekilde açılıp kapanıyor. Ne kadar süre açık kaldığına duty deniyor. Duty büyükse LED parlak, küçükse loş görünüyor. Timer1 sürekli 0'dan 255'e sayıyor. Sayaç OCR1A'dan küçükken D9 açık, büyükken kapalı oluyor.

Kullandığım register'lar:
- DDRB bit 1: D9'u çıkış yapar
- TCCR1A (COM1A1, WGM10) ve TCCR1B (WGM12, CS11): Fast PWM modunu ve prescaler 8'i ayarlar
- OCR1A: duty değeri (0-255)

Kesme: Buton basılınca çip yaptığı işi bırakıp ISR'ye gidiyor, sonra kaldığı yere dönüyor. Buton GND'ye bağlı ve pull-up açık olduğu için pin normalde 1, basınca 0 oluyor. Yani düşen kenarda tetikleniyor.

Kullandığım register'lar:
- EICRA (ISC01 = 1, ISC00 = 0): düşen kenar
- EIMSK (INT0 = 1): INT0'ı açar
- sei(): kesmelere genel izin verir

ADC: Pot'un gerilimini 0-1023 arası bir sayıya çeviriyor.

Kullandığım register'lar:
- ADMUX (REFS0 = 1): referans 5V, kanal A0
- ADCSRA (ADEN = 1, ADPS2:0 = 111): ADC açık, prescaler 128
- ADCSRA ADSC biti: çevrimi başlatır, 0 olunca çevrim bitmiştir

OCR1A en fazla 255 olabiliyor, ADC ise 1023'e kadar çıkıyor. O yüzden ADC değerini 4'e bölüyorum. Mesela ADC 512 iken OCR1A 128 oluyor.


## Görev 2 soruları

PWM frekansı: Sayaç hızı 16.000.000 / 8 = 2.000.000 adım/sn. Bir tur 256 adım olduğu için frekans 2.000.000 / 256 = yaklaşık 7812 Hz.

OCR1A = 64 iken duty: 64 / 256 = yaklaşık %25.

## Görev 3 soruları

Bayrak neden volatile olmalı? Bayrağı sadece ISR değiştiriyor, ana kodda değiştiren yok. Derleyici bayrak hep 0 diye düşünüp kontrolü silebilir. volatile yazınca her seferinde gerçek değeri okuyor.

ISR içinde neden uzun işlem yapılmaz? ISR çalışırken ana program ve diğer kesmeler bekliyor. Uzun sürerse sistem tepki veremez ve bir şeyleri kaçırabilir. O yüzden ISR'de sadece bayrağı set edip çıkıyorum.

## Elektronik sorular

Gerçek bir DC motoru neden doğrudan pinden süremeyiz?
Arduino pini en fazla 20-40 mA civarı akım verebiliyor. LED az akım çektiği için sorun olmadı ama motor çok daha fazla akım çekiyor. Direkt bağlarsam pin ya da çip yanabilir.

Pin ile motor arasına ne koyardık, PWM nereye girerdi?
Araya MOSFET ya da transistör koyardık. PWM sinyali MOSFET'in gate ucuna girerdi. Motor ayrı bir güç kaynağından beslenirdi ve MOSFET onu açıp kapatırdı.

Flyback diyot ne işe yarar?
Motorun içinde bobin var. Akım aniden kesilince bobin ters yönde yüksek bir gerilim üretiyor ve bu MOSFET'i bozabilir. Diyot bu akıma güvenli bir yol veriyor. PWM motoru sürekli açıp kapattığı için bu önemli.

Optokuplör ne işe yarar? E-Stop devresinde nerede işe yarar?
İçinde bir LED ve bir ışık sensörü var, sinyal ışıkla geçiyor. Böylece iki devre elektriksel olarak birbirinden ayrılıyor ve yüksek gerilim ya da gürültü Arduino'ya geçmiyor. E-Stop'ta butonun ya da güç tarafının sinyalini Arduino'ya güvenli şekilde ulaştırmak için kullanılır.

## Wokwi linkleri

- Görev 2: https://wokwi.com/projects/483108863903180801
- Görev 3: https://wokwi.com/projects/483110210689294337
- Görev 4: https://wokwi.com/projects/483102626193959937

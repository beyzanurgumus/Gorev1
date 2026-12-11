# Hafta 4 - Timer, PWM, INT0 ve ADC

## Proje Hakkında

-Arduino Uno kullanılarak Timer1 ile PWM kontrolü
-INT0 harici kesmesi ve ADC ile potansiyometre okuma işlemleri gerçekleştirilmiştir.

## Görev 1 - Number of 1 Bits

-Bir sayının ikilik tabandaki 1 bitleri sayılmıştır. Bit kontrolü için AND (&), sayıyı sağa kaydırmak için sağa kaydırma (>>) operatörü kullanılmıştır.

-Test sonucunda 15 sayısının ikilik karşılığı olan 1111 içerisinde 4 adet 1 biti bulunduğu doğrulanmıştır.

## Görev 2 - Timer1 ve PWM

-Arduino Uno'nun Timer1 zamanlayıcısı kullanılarak D9 pininde 8-bit Fast PWM oluşturulmuştur.

-OCR1A register'ı kullanılarak LED parlaklığı 0 ile 255 arasında kontrol edilmiştir. LED'in nefes alma efekti oluşturulması sağlanmıştır.

### Hesaplamalar

- İşlemci frekansı: 16 MHz
- Prescaler: 8
- PWM adım sayısı: 256
- PWM frekansı: 16.000.000 / (8 × 256) = 7812,5 Hz
- OCR1A = 64 için Duty Cycle: (64 / 255) × 100 = %25,1

## Görev 3 - INT0 ve E-Stop

-D2 pini üzerinden bir buton bağlanarak harici kesme (INT0) yapılandırılmıştır.

-Dahili pull-up direnci kullanılmış ve butona basıldığında düşen kenar kesmesi tetiklenmiştir.

-Kesme fonksiyonu içerisinde yalnızca acil durdurma bayrağı değiştirilmiştir. Ana döngü bu bayrağı kontrol ederek LED'i söndürmüş, Serial Monitor'e "E-STOP" mesajı yazdırmış ve programı kilitlemiştir.

### Kullanılan Registerlar

- EICRA: Kesmenin düşen kenarda tetiklenmesi.
- EIMSK: INT0 kesmesini etkinleştirme.
- sei(): Genel kesmeleri açma.
- volatile: Kesme ile değiştirilen bayrağın güncel değerinin okunmasını sağlama.

## Görev 4 - ADC ve Potansiyometre

-A0 pinine bağlanan potansiyometre ile analog gerilim okunmuştur.  
-ADC kayıtçıları kullanılarak 0-1023 aralığında ölçüm yapılmıştır.

-Okunan ADC değeri 4'e bölünerek 0-255 aralığına dönüştürülmüş ve OCR1A register'ına aktarılmıştır.

-Böylece potansiyometre çevrildikçe LED parlaklığı değiştirilmiştir. 

-Görev 3'teki E-Stop özelliği de korunmuştur.

### Kullanılan Registerlar

- ADMUX: Referans gerilimi ve ADC kanalını seçme.
- ADCSRA: ADC'yi etkinleştirme ve prescaler ayarı.
- ADSC: ADC dönüşümünü başlatma.
- ADC: Ölçülen 10-bit sonucu okuma.

## Elektronik Sorular

### 1. Gerçek bir DC motoru neden Arduino pininden doğrudan süremeyiz?

Çünkü Arduino pinleri motora yetecek kadar akım veremez. Motoru doğrudan bağlarsak Arduino'ya zarar verebiliriz. Bu yüzden motoru ayrı bir devreyle sürmemiz gerekir.

### 2. Motoru sürmek için pin ile motor arasına ne koyardık?

Araya MOSFET veya motor sürücü devresi koyardık. Arduino'dan gelen PWM sinyalini MOSFET'in Gate ucuna vererek motorun hızını ayarlayabilirdik.

### 3. Flyback diyot ne işe yarar?

Motor dururken veya enerjisi kesilirken ters yönde yüksek bir gerilim oluşturabilir. Flyback diyot bu gerilimi engelleyerek devre elemanlarını korur.

### 4. Optokuplör ne işe yarar?

Optokuplör iki devre arasında doğrudan elektrik bağlantısı olmadan sinyal aktarır. E-Stop sisteminde kontrol devresini motorun güç devresinden ayırmak ve korumak için kullanılabilir.


## Wokwi Devre Bağlantıları

## Wokwi Devre Bağlantıları

- Görev 2 - Timer1 PWM: https://wokwi.com/projects/483126476982718465
- Görev 3 - INT0 E-Stop: https://wokwi.com/projects/483131493562604545
- Görev 4 - ADC ve Potansiyometre: https://wokwi.com/projects/483131579803799553


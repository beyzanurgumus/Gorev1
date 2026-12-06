Hafta 3 –  Gömülü C'ye Giriş: Bit ve Register Manipülasyonu

Görev 1 – Mesafe Verisi 
10 adet ölçüm içeren bir mesafe dizisi tanımlandı. Sensör ölçüm sınırları gereği 2 cm altındaki ve 400 cm üzerindeki değerler hatalı kabul edilerek hesaplama dışı bırakıldı.
 * Minimum geçerli mesafe: 15 cm
 * Maksimum geçerli mesafe: 300 cm
 * Geçerli ölçümlerin ortalaması: 75.88 cm

Görev 2 – Bit Düzeyinde İşlemler ve Register Kontrolü
 * SET_BIT: İlgili bit konumunu 1 olarak ayarlar.
 * CLR_BIT: İlgili bit konumunu 0 olarak sıfırlar.
 * TOGGLE_BIT: İlgili bitin mevcut mantıksal durumunu tersler (0 ise 1, 1 ise 0 yapar).
 * READ_BIT: Belirlenen bitin mevcut değerini döndürür.
Uygulama Çıktıları
 * Başlangıç değeri: 5
 * SET_BIT işlemi sonrası: 7
 * CLR_BIT işlemi sonrası: 3
 * TOGGLE_BIT işlemi sonrası: 2
 * READ_BIT çıktısı: 1
 * uint8_t türünde 255 + 1 sonucu: 0
Taşma (Overflow) Durumu
uint8_t, 8 bit genişliğinde işaretsiz bir tam sayı türüdür ve yalnızca 0 ile 255 arasındaki değerleri saklayabilir. Maksimum değer olan 255'e 1 eklendiğinde bit kapasitesi aşılır ve sayaç başa sararak 0 değerini alır.
C ve Python Davranış Farkı
 * C Dili: Sabit bellek genişliğine sahip uint8_t (8 bit) kullanıldığında 255 + 1 işlemi taşmaya yol açar ve sonuç 0 olur.
 * Python: Tam sayılar (integer) dinamik bellek yapısına sahiptir ve 8 bit gibi sabit bir üst sınırla kısıtlanmaz; bu yüzden 255 + 1 işleminin sonucu doğrudan 256 olarak hesaplanır.

Görev 3 – Donanimsal led Kontrolu (Arduino)
Arduino Uno kartının D8, D9, D10 ve D11 dijital pinlerine 4 adet LED bağlantısı gerçekleştirildi.
Gerçekleştirilen Adımlar
 * DDRB yönlendirme register'ı üzerinden PB0–PB3 pinleri çıkış (output) olarak yapılandırıldı.
 * PORTB register'ına doğrudan değer yazılarak dört LED eşzamanlı olarak açılıp kapatıldı.
 * Sola bit kaydırma (<<) operatörü yardımıyla LED'ler üzerinde yürüyen ışık efekti oluşturuldu.
 * İzlenen bit deseni: 1 → 2 → 4 → 8

Görev 4 – Donanımsal Buton Okuma
Arduino Uno üzerindeki D2, D3, D4 ve D5 pinlerine dört adet buton entegre edildi.
 * DDRD register'ı aracılığıyla PD2–PD5 pinleri giriş (input) moduna alındı.
 * PORTD register'ı kullanılarak ilgili pinlerin dahili pull-up dirençleri aktif edildi.
 * Butonların anlık lojik seviyeleri PIND register'ı üzerinden okundu.
 * Mekanik ark (sıçrama) sorununu önlemek amacıyla 20 ms gecikmeli yazılımsal debounce algoritması eklendi.
 * Her bir butona basıldığında eşleştirildiği LED'in durumu terslenecek (toggle) şekilde kurgulandı:
   * D2 Butonu ➔ D8 LED
   * D3 Butonu ➔ D9 LED
   * D4 Butonu ➔ D10 LED
   * D5 Butonu ➔ D11 LED

Wokwi Simülasyon Bağlantıları

GOREV 3 https://wokwi.com/projects/482564730491242497

GOREV 4 https://wokwi.com/projects/482566757381614593

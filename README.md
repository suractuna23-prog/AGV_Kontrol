# Otonom Forklift (AGV) – DC Motor Kontrol ve Acil Durdurma Sistemi

Bu proje, **Mergen Pars – TEKNOFEST Sanayide Robotik Uygulamalar (AGV)** sıfırdan başlayan elektronik görevi kapsamında Tinkercad Circuits üzerinde tasarlanmış ve simüle edilmiştir.

## Bağlantılar
https://www.tinkercad.com/things/iyTG2CoMpuT-agvodev/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=89FGUIQNh3-7Qeo2BKQRsKoQwcNDX2E1czbT3ZJ6Sco
* **1 Dakikalık Çalışma Videosu:** [Simülasyon Videosunu İzle](BURAYA_VIDEO_LINKINI_YAPISTIR)

## Devre Nasıl Çalışır? (Teknik Açıklama)

Bu devrede bir **Arduino Uno**, bir **L293D motor sürücü entegresi**, bir **DC motor**, iki adet **buton (Başlat ve Acil Durdur)** ve bonus olarak hız kontrolü için bir **potansiyometre** kullanılmıştır.

**1. Güç Yönetimi ve Motor Sürücü (L293D):**
Arduino'nun dijital pinleri bir DC motorun ihtiyaç duyduğu yüksek akımı doğrudan karşılayamaz. Bu nedenle kontrol ve güç katları birbirinden ayrılmıştır. L293D entegresinin iç mantık devresi Arduino'nun **5V** hattından (`Power 1`), DC motorun güç katı ise harici bir **9V pilden** (`Power 2`) beslenir. İki güç kaynağının aynı 0V referansını paylaşması için **ortak toprak (Common Ground)** bağlantısı yapılmıştır.

**2. Buton Okuma ve Acil Durdurma (E-Stop) Güvenlik Mantığı:**
Başlat (Pin 2) ve Acil Durdur (Pin 3) butonları, harici direnç karmaşasını azaltmak için Arduino'nun dahili **`INPUT_PULLUP`** dirençleriyle bağlanmıştır. Güvenlik gereği sistem başlangıçta durgun (`motorCalisiyor = false`) başlar. Acil Durdur butonu, Arduino Uno'nun donanımsal kesme (**Hardware Interrupt**) destekleyen **Pin 3**'üne bağlanmıştır. Bu sayede motor çalışırken Acil Durdur butonuna basıldığı anda işlemci `loop()` döngüsünü beklemeden anında kesmeye girer, motorun gücünü keser ve Başlat butonuna tekrar basılana kadar motorun çalışmasını engeller.

**3. Hız Kontrolü (Bonus – PWM ve Potansiyometre):**
Arduino'nun `A0` analog pinine bağlı potansiyometreden okunan `0–1023` aralığındaki gerilim değeri, `map()` fonksiyonu ile `0–255` aralığına ölçeklenir. Elde edilen bu değer, L293D'nin `Enable 1,2` bacağına bağlı **Pin ~9 (PWM)** üzerinden gönderilerek motor hızı kademeli olarak ayarlanır.

## Pin Bağlantı Tablosu

| Bileşen / Pin | Arduino Uno Pini | Görevi |
| :--- | :---: | :--- |
| L293D – Enable 1,2 | `~9` (PWM) | Motor güç kesme ve hız kontrolü |
| L293D – Input 1 | `7` | Motor yön kontrolü |
| L293D – Input 2 | `8` | Motor yön kontrolü |
| Başlat Butonu (Start) | `2` | Motoru başlatma (`INPUT_PULLUP`) |
| Acil Durdur Butonu (E-Stop) | `3` (Interrupt) | Anında durdurma (`FALLING` kesmesi) |
| Potansiyometre (Orta Uç) | `A0` | Analog hız ayarı (0–5V) |

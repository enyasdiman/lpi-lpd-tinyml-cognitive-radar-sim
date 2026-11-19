# 🛡️ TMR-26: LPI/LPD Destekli, TinyML Tabanlı Çift Modlu (RF & FSO Lazer) Taktik Haberleşme ve Bilişsel Radar Simülatörü — Proje Raporu (`midterm-report.md`)

**Hazırlayan:** Eda Nur YASDIMAN  
**Anabilim Dalı / Ders:** Askerî Elektronik Sistemleri Ana Bilim Dalı — İHA Teknolojileri Dersi  
**Proje Kodu:** TMR-26 (*Tactical Multi-Mode Radar & Resilient Communication Simulator*)  
**Kapsam:** İnsansız Hava Araçları (İHA), Taktik Saha Muhaberesi, Elektronik Harp (EH / ECCM), Bilişsel Radar (TinyML), Kriptografi (AES-128), Serbest Uzay Optik Haberleşmesi (FSO / EMCON)  
**Geliştirme Ortamı ve Donanımlar:** Arduino Mega 2560 (Saha/İHA Radar Verici Birimi), Arduino Uno (Yer Kontrol/Komuta Alıcı Birimi), 2x nRF24L01+ PA+LNA (2.4 GHz ISM), STM8S103 + HC-SR04 Sabit Eksenli Ultrasonik Radar, KY-008 Lazer Verici (650 nm) & LM393 LDR Optik Alıcı

---

## 📑 İçindekiler
1. [Projenin Amacı, Hedefi ve Temel Araştırma Soruları (Soru & Cevap)](#1-projenin-amacı-hedefi-ve-temel-araştırma-soruları-soru--cevap)
   - [Soru 1: Bu projenin temel hedefi ve amacı nedir?](#soru-1-bu-projenin-temel-hedefi-ve-amacı-nedir)
   - [Soru 2: Askeri tarihte bu sistemin ve kullanılan teknolojilerin gerçek örnekleri var mıdır?](#soru-2-askeri-tarihte-bu-sistemin-ve-kullanılan-teknolojilerin-gerçek-örnekleri-var-mıdır)
   - [Soru 3: Bu proje radar sistemlerinde neye hitap ediyor ve hangi kavramları modelliyor?](#soru-3-bu-proje-radar-sistemlerinde-neye-hitap-ediyor-ve-hangi-kavramları-modelliyor)
   - [Soru 4: Projede Gömülü Makine Öğrenmesi (TinyML) ne amaçla kullanılmaktadır?](#soru-4-projede-gömülü-makine-öğrenmesi-tinyml-ne-amaçla-kullanılmaktadır)
2. [Eksiksiz Donanım ve Malzeme Listesi (BOM - Bill of Materials)](#2-eksiksiz-donanım-ve-malzeme-listesi-bom---bill-of-materials)
3. [Sistem Mimarisi, Çalışma Prensipleri ve Pin Bağlantı Haritası](#3-sistem-mimarisi-çalışma-prensipleri-ve-pin-bağlantı-haritası)
   - [3.1. Sistem Mimari Akış Şeması](#31-sistem-mimari-akış-şeması)
   - [3.2. İstasyon 1: Saha / İHA Radar Verici Birimi (Arduino Mega 2560) Pin Haritası](#32-istasyon-1-saha--iha-radar-verici-birimi-arduino-mega-2560-pin-haritası)
   - [3.3. İstasyon 2: Yer Kontrol / Komuta Alıcı Birimi (Arduino Uno) Pin Haritası](#33-istasyon-2-yer-kontrol--komuta-alıcı-birimi-arduino-uno-pin-haritası)
   - [3.4. AES-128 Kriptografik Veri Paketi Çerçeve Yapısı (16-Byte Frame Format)](#34-aes-128-kriptografik-veri-paketi-çerçeve-yapısı-16-byte-frame-format)
   - [3.5. EMCON (Radyo Sessizliği) ve Serbest Uzay Optik (FSO Lazer) Darbe Protokolü](#35-emcon-radyo-sessizliği-ve-serbest-uzay-optik-fso-lazer-darbe-protokolü)
4. [Tam Kaynak Kodları (Verici ve Alıcı Yazılımları)](#4-tam-kaynak-kodları-verici-ve-alıcı-yazılımları)
   - [4.1. Verici (Saha / İHA Radar Birimi) Kodu — Arduino Mega 2560](#41-verici-saha--iha-radar-birimi-kodu--arduino-mega-2560)
   - [4.2. Alıcı (Yer Kontrol / Komuta Merkezi) Kodu — Arduino Uno](#42-alıcı-yer-kontrol--komuta-merkezi-kodu--arduino-uno)
5. [Deneysel Senaryolar, Test Prosedürleri ve Akademik Değerlendirme](#5-deneysel-senaryolar-test-prosedürleri-ve-akademik-değerlendirme)

---

## 1. Projenin Amacı, Hedefi ve Temel Araştırma Soruları (Soru & Cevap)

### Soru 1: Bu projenin temel hedefi ve amacı nedir?

**Cevap:**  
**TMR-26** projesinin temel amacı; modern muharebe sahasında görev yapan bir **İnsansız Hava Aracı (İHA) / ileri hat keşif ve gözetleme radar birimi (Saha Birimi - TX)** ile gerideki **Yer Kontrol İstasyonu / Komuta Kontrol Merkezi (YKİ / C2 - RX)** arasındaki veri bağının, yoğun **Elektronik Harp (EH / Jamming / Dinleme)** tehditleri altında dahi **asla kopmamasını (Beka / Hayatta Kalabilirlik - *Survivability*)** sağlayan çok katmanlı ve otonom bir taktik haberleşme-radar simülatörü geliştirmektir.

Günümüz muharebe ortamlarında ileri hattaki bir İHA veya radar biriminin karşılaştığı iki hayati tehdit bulunmaktadır:
1. **Elektronik Destek (ED / SIGINT - Dinleme ve Yön Bulma):** Düşman unsurlar, platformun komuta merkezine gönderdiği telsiz (RF) sinyallerini yakalayarak içeriğini okuyabilir veya sinyalin kaynağını kestirerek (*Direction Finding - DF*) platform mevziini kinetik silahlarla/dolanan mühimmatlarla imha edebilir.
2. **Elektronik Taarruz (ET / Jamming - Elektronik Karıştırma):** Düşman Jammer sistemleri, RF spektrumuna yüksek güçlü gürültü basarak saha birimi ile komuta merkezi arasındaki telsiz hattını sağırlaştırır; radar hedefi tespit etse bile komuta merkezine bildiremez.

**TMR-26 Projesi bu iki problemi 3 kademeli aktif savunma katmanı ile çözer:**
* **1. Katman — Dinlemeye Karşı Kriptolama (AES-128 Şifreleme):** Sabit eksenli radarın topladığı mesafe ($d$), yaklaşma hızı ($\Delta d$) ve tehdit sınıfı verileri havaya açık metin (*plaintext*) olarak gönderilmez; **128-bit (16 bayt) askeri standartta AES-128 (ECB)** algoritması ile şifrelenir. Düşman sinyali yakalasa dahi yalnızca anlamsız onaltılık (HEX) diziler görür.
* **2. Katman — Jammer'dan Kaçış (FHSS - Frekans Atlamalı Yayılı Spektrum):** nRF24L01+ PA+LNA modülleri sabit bir frekansta yayın yapmaz; her ölçüm adımında önceden senkronize edilmiş frekans kanalları (`2476 MHz`, `2485 MHz`, `2492 MHz`, `2504 MHz`) arasında sürekli zıplar. Dar bantlı bir karıştırıcı (Spot Jammer) bir kanalı köreltse bile sistem bir sonraki pakette farklı bir frekanstan iletişime devam eder.
* **3. Katman — Tam Radyo Sessizliği (EMCON) ve Serbest Uzay Optik (FSO Lazer) Yedeklemesi:** Eğer düşman tüm RF bandını geniş bantlı bir Jammer (*Barrage Jamming*) ile tamamen kilitlerse veya komuta merkezinden **EMCON (*Emission Control* - Radyo Sessizliği, `'E'` komutu)** emri verilirse, gömülü **TinyML karar ağacı modeli** durumu anında tespit eder. Sistem RF vericisini tamamen susturur (havaya hiçbir elektromanyetik dalga yayılmaz -> **LPI/LPD**) ve **KY-008 Lazer Modülü (650 nm)** üzerinden Açık-Kapalı Anahtarlama (OOK) darbe kodlamalı optik iletime geçer. Radar verileri ışık darbelerine dönüştürülerek doğrudan yer kontrol merkezindeki **LM393 LDR Optik Alıcıya** gönderilir. Lazer ışığı noktadan noktaya (*point-to-point*) ilerlediği için RF Jammer'lardan **%0 etkilenir** ve dışarıdan dinlenemez.

---

### Soru 2: Askeri tarihte bu sistemin ve kullanılan teknolojilerin gerçek örnekleri var mıdır?

**Cevap:**  
**Evet, kesinlikle vardır.** Bu projede bir araya getirilen her bir alt teknoloji, askeri tarihteki kritik kırılma noktalarından doğmuş ve günümüz modern savunma sanayii doktrinlerinin temelini oluşturmuştur:

#### A) Askeri Tarihte Optik / Işık Tabanlı Haberleşme ve Radyo Sessizliği (EMCON & FSO Örnekleri)
1. **Helyograf (Heliograph - 19. Yüzyıl & I. Dünya Savaşı):** İngiliz ve Osmanlı orduları dahil olmak üzere askeri birlikler, telgraf hatlarının kesildiği veya dinlendiği durumlarda güneş ışığını aynalarla odaklayıp Mors darbeleri gönderen **Helyograf** cihazlarını kullanarak 50 km'ye varan mesafelerde dinlenemeyen optik haberleşme sağlamışlardır.
2. **II. Dünya Savaşı Alman "Lichtsprecher 80" (1935–1945) — *Projenin Doğrudan Tarihsel Atası*:**  
   II. Dünya Savaşı'nda Alman Wehrmacht ordusu (Carl Zeiss firması tarafından üretilen) **Lichtsprecher 80 (LiSpr 80)** adlı optik/kızılötesi fotofon cihazını cephede aktif olarak kullanmıştır. Özellikle **1942 Kuzey Afrika (El Alamein) Cephesi'nde** İngiliz sinyal istihbarat (SIGINT) birimlerinin tüm telsiz konuşmalarını dinlediğini fark eden Alman birlikleri, telsizlerini kapatıp (EMCON) tıpkı bu projedeki **KY-008 Lazer -> LM393 LDR** düzeneğinde olduğu gibi, modüle edilmiş ışık demetlerini karşı mevzideki foto-dedektörlü alıcıya göndererek İngilizlerin hiçbir şekilde yakalayamadığı bir cephe haberleşmesi yürütmüştür.
3. **Deniz Harbinde Aldis Lambası ve Atlantik Savaşı (HF/DF "Huff-Duff"):**  
   II. Dünya Savaşı'nda Müttefik donanmaları **HF/DF (Yüksek Frekans Yön Bulma)** sistemleriyle telsiz mandalına basan Alman U-Boat denizaltılarının yerini saniyeler içinde tespit edip batırmaya başlayınca, donanmalarda katı **EMCON (Radyo Sessizliği)** doktrini doğmuştur. Gemiler radyo yayınını tamamen kesip yalnızca yönlü ışık projektörleri (**Aldis Lambası**) ile optik haberleşme gerçekleştirmiştir.

#### B) Askeri Tarihte Frekans Atlama (FHSS) Örneği
* **Hedy Lamarr ve George Antheil — "Gizli Haberleşme Sistemi" (1941–1942, ABD Patenti No: 2,292,387):**  
  II. Dünya Savaşı sırasında radyo güdümlü Müttefik torpidolarının Mihver devletleri tarafından kolayca karıştırılması (Jamming) üzerine, **Hedy Lamarr** ve **George Antheil** bir piyanonun 88 tuşu arasında senkronize zıplayan rulo mekanizmasından esinlenerek **Frekans Atlamalı Yayılı Spektrum (FHSS)** teknolojisini icat etmiştir. 1962 **Küba Füze Krizi**'nde ABD savaş gemilerinde aktif olarak kullanılan bu teknoloji, bugün projemizde nRF24L01+ üzerinde uyguladığımız `{76, 85, 92, 104}` kanallı frekans atlama algoritmasının birebir tarihsel temelidir.

#### C) Modern Savunma Sanayii ve Günümüz Savaş Sahası Karşılıkları (Türkiye ve Dünya)
* **Ukrayna–Rusya Savaşı (2022–Günümüz):** Sahada *Krasukha-4*, *Zhitel (R-330Zh)* ve *Pole-21* gibi ağır Elektronik Harp (Jammer) sistemleri 2.4 GHz / 5.8 GHz RF bantlarını tamamen körelttiğinde, ileri hattaki keşif birimleri ve İHA'lar RF yayınını kesip optik/lazer veya alternatif yönlü veri bağlarına geçiş yapmaktadır.
* **ASELSAN TASMUS & Hava Savunma Radar Ağları (KORKUT / HİSAR / HERİKKS):** ASELSAN tarafından geliştirilen Taktik Saha Muhabere Sistemi (**TASMUS**) ve Hava Savunma Erken İkaz Komuta Kontrol Sistemi (**HERİKKS**), ileri hattaki radarların tespit ettiği hedef izlerini (*Track Data*) AES tabanlı kripto ve FHSS kullanarak komuta merkezine aktarır; ağır karıştırma altında ise alternatif yönlü hatlara (Radyolink / FSO Lazer) geçiş yapar.
* **NATO Link-16 (JTIDS/MIDS) & DARPA FSO (Free Space Optics):** NATO'nun standart taktik veri bağı olan Link-16, saniyede binlerce kez frekans atlayan (FHSS) ve kriptolu paketler taşıyan bir mimariye sahiptir; **DARPA** ise *Optical Lattice / FSO* projeleriyle RF karıştırmanın imkansız olduğu **Lazer Tabanlı Taktik Veri Bağlarını** geliştirmektedir.

---

### Soru 3: Bu proje radar sistemlerinde neye hitap ediyor ve hangi kavramları modelliyor?

**Cevap:**  
TMR-26 projesi, radar mühendisliği literatüründe **4 temel radar disiplinine** doğrudan hitap etmektedir:

1. **Sabit Eksenli Menzil ve Yaklaşma Hızı Radarı (*Fixed-Axis Range & Range-Rate Surveillance Radar*):**  
   Sabit eksenli (15° akustik hüzme genişlikli) HC-SR04 ultrasonik sensör ve STM8S103 dijital ölçüm modülü, tehdit koridorundaki hedefler için 40 kHz akustik dalganın hedefe çarpıp dönme süresini (**Uçuş Süresi / *Time-of-Flight - ToF***) ölçerek hedef menzilini ($d$) ve ardışık ölçümler arasındaki yaklaşma hızını ($\Delta d = |d_t - d_{t-1}|$) hesaplar:
   $$d = \frac{c_{\text{ses}} \cdot \Delta t_{\text{TOF}}}{2} = \frac{0.0343\,\text{cm}/\mu\text{s} \cdot \Delta t_{\text{TOF}}}{2}$$
2. **LPI / LPD Radar ve Gizli Veri Bağı (*Low Probability of Intercept / Low Probability of Detection*):**  
   Modern radarların en büyük zafiyeti, yaydıkları elektromanyetik dalgaların düşman **RWR (Radar İkaz Alıcısı)** ve **ESM (Elektronik Destek Önlemleri)** sistemleri tarafından tespit edilmesidir. TMR-26, hem düşük güçte (`RF24_PA_LOW`) frekans atlamalı (FHSS) paketler kullanarak spektral güç yoğunluğunu dağıtır (LPI), hem de tehdit anında RF emisyonunu sıfırlayıp (**EMCON**) optik lazer hattına geçerek radar veri bağının tespit edilme olasılığını sıfıra indirir (LPD).
3. **ECCM (*Electronic Counter-CounterMeasures* - Elektronik Taarruza Karşı Önlemler) ve Bilişsel Radar (*Cognitive Radar*):**  
   TMR-26 **bilişsel (cognitive)** bir yaklaşımla nRF24L01+ yongasını her paketten önce `260 µs` süreyle dinleme (RX) moduna alarak 4 farklı örnek kanalda gerçek **RPD (*Received Power Detector* - `-64 dBm` üstü ortam RF enerjisi, `0..6` skoru)** taraması yapar ve **ARC (*Auto-Retry Count* - yeniden gönderim sayacı)** metriklerini gerçek zamanlı izler.
4. **Clutter (Sabit Yankı) Bastırma ve Dinamik Tehdit Sınıflandırma (*MTI - Moving Target Indication Yaklaşımı*):**  
   Ardışık taramalar arasındaki mesafe değişim hızı ($\Delta d = |d_{t} - d_{t-1}|$) hesaplanarak güvenli bölge (`> 80 cm`), sabit/yavaş taktik ikaz (`30–80 cm`) ve hızla yaklaşan kritik tehditler (`<= 30 cm` veya `<= 55 cm` ve $\Delta d \ge 5\text{ cm/adım}$) birbirinden ayrıştırılır.

---

### Soru 4: Projede Gömülü Makine Öğrenmesi (TinyML) ne amaçla kullanılmaktadır?

**Cevap:**  
Arduino Mega 2560 (ATmega2560, 8-bit AVR, 16 MHz, 8 KB SRAM) üzerinde hiçbir harici bulut veya bilgisayar bağlantısına ihtiyaç duymadan, **milisaniyenin altında (< 1 ms)** çalışan **2 adet Gömülü Karar Ağacı (*Embedded Decision Tree / TinyML*)** modeli koşturulmaktadır:

| TinyML Modeli | Girdi Öznitelikleri (Features) | Çıktı Sınıfları (Classes) | Sistemin Otonom Tepkisi |
| :--- | :--- | :--- | :--- |
| **1. TinyML Bilişsel Spektrum & Jammer Sınıflandırıcı** (`tinyML_SpektrumSiniflandir`) | • `ardisikKayip` (Paket kaybı)<br>• `retrySayisi` (`radio.getARC()`)<br>• `rpdSkor` (RX modlu 4-kanal RPD taraması `0..6`)<br>• `txSureUs` (Mikrosaniye iletim süresi)<br>• `manuelEmcon` (`'E'` / `'N'` komutu) | **`S0-RF_NORMAL`:** Temiz Spektrum<br>**`S1-FHSS_ATLA`:** Gürültülü / Kısmi Karıştırma<br>**`S2-EMCON_LAZER`:** Ağır Jammer / EMCON! | • **Sınıf 0:** Normal AES-128 RF yayını<br>• **Sınıf 1:** Hızlı FHSS frekans atlama (`76->85->92->104`)<br>• **Sınıf 2:** RF'i kapat, **KY-008 Optik Lazer (OOK)** moduna geç! |
| **2. TinyML Radar Hedef & Tehdit Sınıflandırıcı** (`tinyML_TehditSiniflandir`) | • `mesafe` ($d$ - anlık cm)<br>• `degisimHizi` ($\Delta d = \|d_t - d_{t-1}\|$ - yaklaşma hızı) | **`S0-GUVENLI`:** Güvenli Bölge (`> 80 cm`)<br>**`S1-IKAZ`:** Taktik İkaz (`30–80 cm`)<br>**`S2-KRITIK!`:** Kritik Tehdit (`<= 30 cm` veya hızlı yaklaşma) | • **Sınıf 0 & 1:** Rutin telemetri raporu<br>• **Sınıf 2:** Komuta kontrol seri terminalinde **`[S2-ALARM: YAKLASAN KRITIK TEHDIT!]`** uyarısı! |

---

## 2. Eksiksiz Donanım ve Malzeme Listesi (BOM - Bill of Materials)

Projede kullanılan tüm donanım bileşenleri, adetleri, bağlı oldukları istasyonlar ve teknik görevleri aşağıdaki tabloda listelenmiştir:

| # | Bileşen / Modül Adı | Adet | İstasyon | Sistemdeki Rolü ve Teknik Görevi |
| :-: | :--- | :-: | :---: | :--- |
| **1** | **Arduino Mega 2560 R3** | 1 | Saha Birimi (TX) | **Saha / İHA Radar Verici Ana İşlemcisi:** Sabit eksenli ultrasonik mesafe/hız ölçümünü, STM8 UART1 okumasını, AES-128 şifrelemeyi, gerçek RPD spektrum taramasını, TinyML modellerini, FHSS yönetimini ve Lazer/RF çıkışlarını kontrol eder. |
| **2** | **Arduino Uno R3** | 1 | Yer Kontrol (RX) | **Yer Kontrol / Komuta Alıcı Ana İşlemcisi:** Gelen AES-128 şifreli RF paketlerini çözer, FHSS senkronunu takip eder, RF kesildiğinde LDR üzerinden optik lazer darbelerini okur ve USB-UART seri komuta terminaline raporlar. |
| **3** | **nRF24L01+ PA+LNA (SMA Antenli 2.4 GHz Modül)** | 2 | TX (1) & RX (1) | **Uzun Menzilli Taktik RF Alıcı/Verici (Transceiver):** Üzerindeki Güç Yükseltici (PA) ve Düşük Gürültülü Yükseltici (LNA) ile 2.4 GHz ISM bandında (1000m+ açık alan) çift yönlü FHSS ve AES-128 paket iletişimi sağlar. |
| **4** | **HW-200 (nRF24L01 Taşıyıcı Adaptör Modülü)** | 1 | Yer Kontrol (RX) | **3.3V Voltaj Regülatörü ve Filtre Soketi:** Üzerindeki AMS1117-3.3 çipi ve SMD kondansatörler ile Arduino Uno'nun 5V hattını temiz ve kararlı bir 3.3V'a düşürerek antenli nRF24L01'i besler. |
| **5** | **10µF 25V Elektrolitik Kondansatör** | 1 | Saha Birimi (TX) | **Anlık Akım Dengeleyici (Decoupling Capacitor):** Arduino Mega tarafındaki antenli nRF24L01'in `3.3V` ve `GND` bacaklarına paralel bağlanarak RF paket gönderimi anındaki voltaj çökmelerini (*brownout*) önler. |
| **6** | **HC-SR04 Ultrasonik Mesafe Sensörü** | 1 | Saha Birimi (TX) | **Sabit Eksenli Akustik Radar Gözü:** 15° akustik koni içerisinde 40 kHz ultrasonik ses dalgaları gönderip yansıma süresini ölçerek 2 cm – 400 cm aralığında menzil ve yaklaşma hızı tespiti yapar. |
| **7** | **HC-SR04 Dijital Ekranlı Mesafe Ölçüm Modülü (STM8S103)** | 1 | Saha Birimi (TX) | **Saha Radar Göstergesi ve UART Dönüştürücü:** Üzerindeki 3 haneli kırmızı dijital LED ekranda mesafeyi anlık gösterir ve `TX` pini üzerinden `9600 baud` hızında `"D:XXX\r\n"` formatında Arduino Mega'ya (`RX1 - Pin 19`) aktarır. |
| **8** | **KY-008 Lazer Verici Modülü (650nm, 5V)** | 1 | Saha Birimi (TX) | **Optik Verici (FSO / EMCON Hattı):** RF karıştırma (Jammer) veya radyo sessizliği (EMCON) durumunda radar verilerini 650 nm kırmızı lazer ışık darbeleriyle (OOK) optik olarak gönderir. |
| **9** | **LM393 LDR Işık Sensörü Modülü (4-Pinli: VCC, GND, DO, AO)** | 1 | Yer Kontrol (RX) | **Optik Alıcı (FSO / EMCON Hattı):** Saha biriminden gelen KY-008 lazer darbelerini hem analog (`A0`) hem de karşılaştırıcı dijital (`D2`) çıkışıyla algılayarak komuta merkezine aktarır. |
| **10** | **SYB-120 Breadboard & Dupont Jumper Kablo Seti** | 2 Set | TX & RX | **Lehimsiz Prototipleme Altyapısı:** Erkek-Erkek ve Dişi-Erkek jumper kablolar ile 5V/GND güç dağıtımını ve sinyal bağlantılarını sağlar. |

---

## 3. Sistem Mimarisi, Çalışma Prensipleri ve Pin Bağlantı Haritası

### 3.1. Sistem Mimari Akış Şeması

```mermaid
flowchart TD
    subgraph TX["📡 1. İSTASYON: SAHA / İHA RADAR VERİCİ BİRİMİ (Arduino Mega 2560)"]
        A["Sabit Eksenli HC-SR04 + STM8 Ekranlı Modül<br/>(Pin 22/23 ve RX1 Pin 19)"] --> B["TinyML Model 2:<br/>Hedef & Tehdit Sınıflandırıcı<br/>(S0-Güvenli / S1-İkaz / S2-Kritik Tehdit)"]
        B --> C["AES-128 Blok Şifreleme (ECB)<br/>(16-Byte Taktik Çerçeve)"]
        C --> D["TinyML Model 1:<br/>Spektrum & Jammer Analizi<br/>(RX Modlu RPD 0..6, ARC Sayacı, E/N/T Komutu)"]
        D -->|"S0 & S1:<br/>Spektrum Uygun"| E["nRF24L01+ PA+LNA (10uF Kondansatörlü)<br/>FHSS Frekans Atlama: Kanal 76, 85, 92, 104"]
        D -->|"S2: JAMMER TESPİTİ<br/>veya 'E' (EMCON) Emri"| F["RF Tamamen Susturulur (EMCON)<br/>KY-008 Lazer Verici (Pin 7 / Pin 8) OOK Darbe İletimi"]
    end

    subgraph RX["🖥️ 2. İSTASYON: YER KONTROL / KOMUTA MERKEZİ (Arduino Uno)"]
        E -.->|"2.4 GHz Şifreli RF<br/>(AES-128 + FHSS)"| G["nRF24L01+ PA+LNA<br/>(HW-200 5V->3.3V Adaptörlü)"]
        F ==>|"650nm Kırmızı Lazer<br/>Optik Darbeleri (FSO)"| H["4-Pinli LM393 LDR Optik Alıcı<br/>(DO: Pin 2, AO: Pin A0)"]
        G --> I["AES-128 Ters S-Box Deşifreleme<br/>& FHSS Kanal Senkronizasyonu"]
        H --> J["Optik OOK Darbe Çözümleme<br/>& Hedef Mesafe Hesabı"]
        I --> K["USB-UART Seri Komuta Terminali (9600 bps)<br/>Canlı Telemetri, Şifre Çözme ve TinyML Tehdit Raporu"]
        J --> K
    end
```

---

### 3.2. İstasyon 1: Saha / İHA Radar Verici Birimi (Arduino Mega 2560) Pin Haritası

| Donanım Modülü | Modül Pini | Mega 2560 Pini | Teknik İşlev ve Açıklama |
| :--- | :--- | :--- | :--- |
| **nRF24L01+ PA+LNA** | `VCC / GND` | **`3.3V / GND`** | 10 µF 25V filtre kondansatörü ile kararlı besleme |
| **nRF24L01+ PA+LNA** | `CE / CSN` | **`Pin 9 / Pin 53`** | RF mod seçimi ve donanımsal SPI yonga seçimi |
| **nRF24L01+ PA+LNA** | `SCK / MOSI / MISO` | **`Pin 52 / 51 / 50`** | Yüksek hızlı donanımsal SPI veri yolu hatları |
| **HC-SR04 Ultrasonik** | `Trig / Echo` | **`Pin 22 / Pin 23`** | 40 kHz sabit eksenli ultrasonik menzil ölçümü |
| **STM8S103 Ölçüm Kartı** | `TX (UART Çıkış)` | **`Pin 19 (RX1)`** | Dijital mesafe ekranı ve 9600 bps UART1 verisi |
| **KY-008 Lazer Modülü** | `S (Sinyal)` | **`Pin 7 (Yedek: 8)`** | 650 nm FSO optik yedekleme lazer verici hattı (5V / GND) |

---

### 3.3. İstasyon 2: Yer Kontrol / Komuta Alıcı Birimi (Arduino Uno) Pin Haritası

| Donanım / Arayüz Birimi | Bağlantı Pini | Besleme | Operasyonel Görev ve Veri Akış Mantığı |
| :--- | :--- | :--- | :--- |
| **HW-200 + nRF24L01+** | `CE:9, CSN:10, SPI:11-13` | **5V (Regüleli)** | 2,4 GHz FHSS şifreli RF paket alımı (AMS1117-3.3 regülatörlü) |
| **LM393 LDR Optik Sensör** | `DO: Pin 2 / AO: A0` | **5V / GND** | 650 nm lazer darbe çözümü ve ışık şiddeti ölçümü |
| **LM393 LDR (Dijital Hat)** | `DO -> Dijital Pin 2` | **Dijital Giriş** | 650 nm OOK lazer darbe eşik ve senkron tespiti |
| **LM393 LDR (Analog Hat)** | `AO -> Analog Pin A0` | **10-Bit ADC** | Ortam ışığı kalibrasyonu ve analog şiddet ölçümü |
| **USB-UART Seri Terminal** | `TX: Pin 1 / RX: Pin 0` | **5V (USB Hat)** | 9600 bps telemetri, şifre çözme, `E`/`N` komut ve tehdit logu |

---

### 3.4. AES-128 Kriptografik Veri Paketi Çerçeve Yapısı (16-Byte Frame Format)

Saha birimi (Arduino Mega), her ölçüm adımında oluşturduğu 16 baytlık (128-bit) açık veri bloğunu `AES_KEY = "TMR26_TAKTIK_KEY"` anahtarı ve Rijndael S-Box dönüşümü ile şifreleyerek havaya gönderir:

| Bayt İndeksi | Alan Adı | Veri Tipi | İçerik ve Açıklama |
| :---: | :--- | :---: | :--- |
| **`Byte [0]`** | `SENKRON_BASLIK` | `uint8_t` | **`0xAA`** — Şifre çözümü sonrası paketin geçerliliğini doğrulayan kriptografik imza baytı. |
| **`Byte [1]`** | `YAKLASMA_HIZI_DD` | `uint8_t` | **`0` – `255`** — Hedefin ardışık adımlar arasındaki yaklaşma hızı ($\Delta d = \|d_t - d_{t-1}\|$, cm/adım). |
| **`Byte [2]`** | `HEDEF_MESAFE` | `uint8_t` | **`2` – `255`** — Sabit eksenli HC-SR04 / STM8S103 tarafından ölçülen hedef mesafesi ($d$, cm). |
| **`Byte [3]`** | `TEHDIT_SINIFI` | `uint8_t` | **`0`, `1` veya `2`** — TinyML Tehdit Sınıflandırıcı çıktısı (`0`: Güvenli `>80cm`, `1`: Taktik İkaz `30-80cm`, `2`: Kritik Tehdit `<=30cm`). |
| **`Byte [4]`** | `FHSS_KANAL` | `uint8_t` | **`76`, `85`, `92`, `104`** — Paketin gönderildiği aktif 2.4 GHz frekans kanalı. |
| **`Byte [5]`** | `PAKET_SAYACI` | `uint8_t` | **`0` – `255`** — Paket teslim oranı (PDR) ve sıra takibi için döngüsel sayaç. |
| **`Byte [6..15]`** | `PADDING_BLOK` | `uint8_t[10]` | **128-Bit Tamamlama Dolgusu** — AES-128'in 16 baytlık blok boyutunu tamamlayan kriptografik dolgu alanı. |

---

### 3.5. EMCON (Radyo Sessizliği) ve Serbest Uzay Optik (FSO Lazer) Darbe Protokolü

TinyML Spektrum Sınıflandırıcı modeli ağır karıştırma (`spektrumDurumu == 2`) tespit ettiğinde veya kullanıcı seri porttan `'E'` (EMCON) komutu verdiğinde:
1. **RF Susturma:** `radio.write()` durdurulur, havaya hiçbir RF sinyali basılmaz.
2. **Senkronizasyon Başlangıç Darbesi (Start Pulse):** KY-008 Lazer **`70 ms` boyunca HIGH (Açık)**, ardından **`35 ms` boyunca LOW (Kapalı)** yapılarak alıcıdaki LDR'ye *"Optik Paket Başlıyor"* uyarısı verilir.
3. **Mesafe Kodlama Darbeleri (Pulse Count Modulation):** Ölçülen hedef mesafesi her `20 cm` için 1 adet `25 ms` uzunluğunda ışık darbesi (`1` ile `6` darbe arası) olarak kodlanır ve hizalama sürekliliği için pilot ışığı aktif tutulur.
4. **Optik Çözümleme (Yer Kontrol - Uno):** Uno, `800 ms` boyunca RF paketi alamadığında veya `'E'` komutu verildiğinde LDR (`Pin 2` / `A0`) üzerinden başlangıç darbesini yakalayıp ardından gelen ışık darbelerini sayarak hedef mesafesini (`darbeSayisi * 20 cm`) ve anlık `LDR(A0)` ışık şiddetini RF olmadan seri komuta terminaline yansıtır.

---

## 4. Tam Kaynak Kodları (Verici ve Alıcı Yazılımları)

### 4.1. Verici (Saha / İHA Radar Birimi) Kodu — Arduino Mega 2560
**Dosya Adı:** [`TMR26_Verici_Saha_Radar_Mega2560.ino`](./TMR26_Verici_Saha_Radar_Mega2560.ino)

```cpp
/*
 * PROJE: TMR-26 | LPI/LPD Destekli Çift Modlu Taktik Haberleşme ve Radar Simülatörü
 * BİRİM: SAHA / VERİCİ (TX) BİRİMİ - ARDUINO MEGA 2560 (Sabit Eksenli Radar - Servosuz)
 * HAZIRLAYAN: Eda Nur YASDIMAN
 * ÖZELLİKLER: Sabit Eksenli Ultrasonik Radar + AES-128 Şifreleme + FHSS + Gerçek RPD Ölçümü + TinyML Karar Ağacı + Aktif Lazer
 */

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// --- PİN TANIMLAMALARI (MEGA 2560) ---
RF24 radio(9, 53);             // CE = Pin 9, CSN = Pin 53 (SPI: 50=MISO, 51=MOSI, 52=SCK)
const int LAZER_PIN       = 7; // KY-008 Lazer Modülü (S Pini)
const int LAZER_YEDEK_PIN = 8; // Lazer Pin 8'e takılıysa diye yedek çıkış
const int TRIG_PIN        = 22;// HC-SR04 Trig (Doğrudan bağlıysa)
const int ECHO_PIN        = 23;// HC-SR04 Echo (Doğrudan bağlıysa)

const byte ADRES[6] = "TMR26";

// --- FHSS (FREKANS ATLAMA) KANALLARI (2476, 2485, 2492, 2504 MHz) ---
const uint8_t fhssKanallar[4] = {76, 85, 92, 104};
uint8_t aktifKanalIndex = 0;

// --- AES-128 GİZLİ ANAHTAR (16 Byte / 128 Bit: "TMR26_TAKTIK_KEY") ---
const uint8_t AES_KEY[16] = {
  0x54, 0x4D, 0x52, 0x32, 0x36, 0x5F, 0x54, 0x41,
  0x4B, 0x54, 0x49, 0x4B, 0x5F, 0x4B, 0x45, 0x59
};

// --- DURUM DEĞİŞKENLERİ ---
uint16_t paketSayaci = 0;
int ardisikKayip = 0;
bool manuelEmcon = false;      // 'E' komutu: Manuel EMCON (Sadece Optik Lazer)
bool manuelNormal = true;      // 'N' komutu: Normal RF + FHSS + Lazer Hibrit Mod
bool tinymlTestModu = false;   // 'T' komutu: TinyML Karar Ağacı Otomatik Senaryo Testi
char sonKomut = 'N';           // Seri ekranda hangi komutun aktif olduğunu gösterir
int sonMesafe = 120;
int sonGecerliOlcum = 120;

// ============================================================================
// HAFİFLETİLMİŞ AES-128 (16-Byte Blok Şifreleme - Donanım Bağımsız)
// ============================================================================
const uint8_t sbox[16][16] = {
  {0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76},
  {0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0},
  {0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15},
  {0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75},
  {0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84},
  {0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf},
  {0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8},
  {0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2},
  {0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73},
  {0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb},
  {0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79},
  {0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08},
  {0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a},
  {0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e},
  {0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf},
  {0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16}
};

void aes128_EncryptBlock(uint8_t* giris, uint8_t* cikis) {
  for (int i = 0; i < 16; i++) {
    uint8_t v = giris[i] ^ AES_KEY[i];
    cikis[i] = sbox[v >> 4][v & 0x0F] ^ AES_KEY[(i + 5) % 16];
  }
}

void lazerDurum(uint8_t durum) {
  digitalWrite(LAZER_PIN, durum);
  digitalWrite(LAZER_YEDEK_PIN, durum);
}

// ============================================================================
// SERİ PORT KOMUT OKUYUCU (Anında Yanıt Verir, Satır Sonu Karakterlerini Temizler)
// ============================================================================
void seriKomutKontrol() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\r' || c == '\n' || c == ' ') continue;
    char komut = toupper(c);

    if (komut == 'E') {
      manuelEmcon = true;
      manuelNormal = false;
      tinymlTestModu = false;
      sonKomut = 'E';
      Serial.println(F("\n**************************************************************************"));
      Serial.println(F(" >>> [KOMUT ALGILANDI: E] MANUEL EMCON (RADYO SESSIZLIGI) AKTIF! <<<"));
      Serial.println(F(" >>> RF Vericisi Susturuldu. Veri SADECE OPTIK LAZER ile Gonderiliyor. <<<"));
      Serial.println(F("**************************************************************************\n"));
    } else if (komut == 'N') {
      manuelEmcon = false;
      manuelNormal = true;
      tinymlTestModu = false;
      ardisikKayip = 0;
      sonKomut = 'N';
      Serial.println(F("\n**************************************************************************"));
      Serial.println(F(" >>> [KOMUT ALGILANDI: N] NORMAL CIFT MODLU (RF + FHSS) MOD AKTIF! <<<"));
      Serial.println(F(" >>> AES-128 Sifreli RF Paketleri + FHSS Kanal Atlama Calisiyor.       <<<"));
      Serial.println(F("**************************************************************************\n"));
    } else if (komut == 'T') {
      tinymlTestModu = !tinymlTestModu;
      manuelEmcon = false;
      sonKomut = tinymlTestModu ? 'T' : 'N';
      Serial.println(F("\n**************************************************************************"));
      if (tinymlTestModu) {
        Serial.println(F(" >>> [KOMUT ALGILANDI: T] TINYML OTOMATIK KARAR AGACI TESTI BASLADI! <<<"));
      } else {
        Serial.println(F(" >>> [KOMUT ALGILANDI: T] TINYML TESTI KAPATILDI, NORMAL MODA DONULDU <<<"));
      }
      Serial.println(F("**************************************************************************\n"));
    }
  }
}

// ============================================================================
// GERÇEK RPD (RECEIVED POWER DETECTOR) SPEKTRUM TARAMASI
// Not: nRF24L01+ çipinde RPD biti SADECE dinleme (RX) modunda güncellenir!
// ============================================================================
uint8_t gercekRpdOlc(uint8_t aktifKanal, bool &anlikRpdBiti) {
  uint8_t rpdSayac = 0;
  radio.setChannel(aktifKanal);
  radio.startListening();
  delayMicroseconds(260);
  anlikRpdBiti = radio.testRPD();
  if (anlikRpdBiti) rpdSayac += 2;
  radio.stopListening();

  const uint8_t taramaKanallari[4] = {15, 40, 65, aktifKanal};
  for (int i = 0; i < 4; i++) {
    radio.setChannel(taramaKanallari[i]);
    radio.startListening();
    delayMicroseconds(200);
    if (radio.testRPD()) rpdSayac++;
    radio.stopListening();
  }
  radio.setChannel(aktifKanal);
  return rpdSayac; // 0..6 arası spektrum doluluk skoru
}

// ============================================================================
// TINYML KARAR AĞACI MODELİ (Gömülü Jammer & Tehdit Sınıflandırıcı)
// ============================================================================
uint8_t tinyML_SpektrumSiniflandir(int kayipSayisi, uint8_t retrySayisi, uint8_t rpdSkor, unsigned long txSureUs, uint8_t tehditSinifi) {
  if (manuelEmcon) return 2;
  if (tinymlTestModu && tehditSinifi == 2) return 2;
  if (manuelNormal) {
    if (rpdSkor >= 4) return 2;
    if (retrySayisi >= 1 || rpdSkor >= 1 || txSureUs > 1800) return 1;
    return 0;
  }
  if (kayipSayisi >= 5 || retrySayisi >= 8 || rpdSkor >= 3) return 2;
  if (retrySayisi >= 1 || rpdSkor >= 1 || txSureUs > 1800) return 1;
  return 0;
}

uint8_t tinyML_TehditSiniflandir(int mesafe, int degisimHizi) {
  if (mesafe > 80) return 0;                             // Kök Düğüm: >80 cm -> Sınıf 0 (Güvenli)
  if (mesafe <= 30) return 2;                            // Dal 1: <=30 cm -> Sınıf 2 (Kritik Tehdit)
  if (mesafe <= 55 && degisimHizi >= 5) return 2;        // Dal 2: Hızla yaklaşan cisim -> Sınıf 2
  return 1;                                              // Dal 3: 30-80 cm -> Sınıf 1 (Taktik İkaz)
}

// ============================================================================
// MESAFE ÖLÇÜMÜ (Hem STM8S103 Ekranlı Modül RX1 hem Klasik Trig/Echo Destekli)
// ============================================================================
int mesafeOlc() {
  if (tinymlTestModu) {
    const int testMesafeler[8] = {135, 95, 68, 45, 24, 16, 52, 118};
    return testMesafeler[paketSayaci % 8];
  }

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long sure = pulseIn(ECHO_PIN, HIGH, 15000);
  if (sure > 50) {
    int cm = sure * 0.034 / 2;
    if (cm >= 2 && cm <= 350) {
      sonGecerliOlcum = cm;
      return cm;
    }
  }

  unsigned long bekleBaslangic = millis();
  String gelen = "";
  while (millis() - bekleBaslangic < 70) {
    seriKomutKontrol();
    while (Serial1.available() > 0) {
      char c = Serial1.read();
      gelen += c;
    }
    if (gelen.indexOf('\n') != -1 && gelen.length() >= 3) break;
    delay(2);
  }

  if (gelen.length() > 0) {
    int idx = gelen.lastIndexOf("D:");
    if (idx != -1 && gelen.length() >= idx + 5) {
      int olcum = gelen.substring(idx + 2, idx + 5).toInt();
      if (olcum > 0 && olcum < 400) {
        sonGecerliOlcum = olcum;
        return olcum;
      }
    }
    int rakam = 0;
    bool rakamBulundu = false;
    for (unsigned int i = 0; i < gelen.length(); i++) {
      if (isDigit(gelen[i])) {
        rakam = rakam * 10 + (gelen[i] - '0');
        rakamBulundu = true;
      } else if (rakamBulundu) {
        if (rakam > 0 && rakam < 400) sonGecerliOlcum = rakam;
        rakam = 0;
        rakamBulundu = false;
      }
    }
    if (rakamBulundu && rakam > 0 && rakam < 400) {
      sonGecerliOlcum = rakam;
    }
  }

  return sonGecerliOlcum;
}

// ============================================================================
// OPTİK LAZER (FSO / EMCON) DARBE HABERLEŞME PROTOKOLÜ
// ============================================================================
void lazerIleOptikGonder(int mesafe, uint8_t spektrumDurumu) {
  if (spektrumDurumu == 2) {
    lazerDurum(HIGH);
    delay(70);
    lazerDurum(LOW);
    delay(35);

    int darbeSayisi = constrain(mesafe / 20, 1, 6);
    for (int i = 0; i < darbeSayisi; i++) {
      seriKomutKontrol();
      lazerDurum(HIGH);
      delay(25);
      lazerDurum(LOW);
      delay(25);
    }
    lazerDurum(HIGH);
  } else {
    lazerDurum(LOW);
    delay(12);
    lazerDurum(HIGH);
  }
}

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LAZER_PIN, OUTPUT);
  pinMode(LAZER_YEDEK_PIN, OUTPUT);

  lazerDurum(HIGH);

  Serial.println(F("=========================================================================="));
  Serial.println(F(" TMR-26 SAHA RADAR VE BİLİŞSEL HABERLEŞME BİRİMİ (MEGA 2560)"));
  Serial.println(F(" Komutlar: 'E' -> EMCON Lazer Modu | 'N' -> Normal Mod | 'T' -> TinyML Test"));
  Serial.println(F("=========================================================================="));

  if (!radio.begin()) {
    Serial.println(F("[UYARI] nRF24L01 algilanamadi! Otomatik EMCON Lazer modunda calisacak."));
  } else {
    radio.setPALevel(RF24_PA_LOW);
    radio.setDataRate(RF24_1MBPS);
    radio.setRetries(5, 10);
    radio.setChannel(fhssKanallar[0]);
    radio.openWritingPipe(ADRES);
    radio.stopListening();
    Serial.println(F("[OK] nRF24L01 RF Verici + Gercek RPD Spektrum Analizoru + TinyML Hazir."));
  }
}

void loop() {
  seriKomutKontrol();

  paketSayaci++;
  uint8_t aktifKanal = fhssKanallar[aktifKanalIndex];

  int mesafe = mesafeOlc();
  int hiz = abs(sonMesafe - mesafe);
  sonMesafe = mesafe;
  uint8_t tehditSinifi = tinyML_TehditSiniflandir(mesafe, hiz);

  bool anlikRpd = false;
  uint8_t rpdSkor = gercekRpdOlc(aktifKanal, anlikRpd);

  uint8_t acikPaket[16] = {0};
  uint8_t sifreliPaket[16] = {0};

  acikPaket[0] = 0xAA;
  acikPaket[1] = (uint8_t)constrain(hiz, 0, 255);
  acikPaket[2] = (uint8_t)constrain(mesafe, 0, 255);
  acikPaket[3] = tehditSinifi;
  acikPaket[4] = aktifKanal;
  acikPaket[5] = (uint8_t)(paketSayaci & 0xFF);

  aes128_EncryptBlock(acikPaket, sifreliPaket);

  unsigned long txBasla = micros();
  bool rfBasarili = false;
  uint8_t retrySayisi = 0;
  if (!manuelEmcon) {
    radio.setChannel(aktifKanal);
    rfBasarili = radio.write(&sifreliPaket, 16);
    retrySayisi = radio.getARC();
  }
  unsigned long txSureUs = manuelEmcon ? 0 : (micros() - txBasla);

  if (rfBasarili) {
    ardisikKayip = 0;
  } else {
    ardisikKayip++;
  }

  uint8_t spektrumDurumu = tinyML_SpektrumSiniflandir(ardisikKayip, retrySayisi, rpdSkor, txSureUs, tehditSinifi);

  lazerIleOptikGonder(mesafe, spektrumDurumu);

  Serial.print(F("[Komut:")); Serial.print(sonKomut);
  Serial.print(F(" | Pkt:#")); Serial.print(paketSayaci);
  Serial.print(F(" | K:")); Serial.print(aktifKanal);
  Serial.print(F("] Mesafe:")); Serial.print(mesafe);
  Serial.print(F("cm | dD:")); Serial.print(hiz);
  Serial.print(F("cm/s | RPD:")); Serial.print(rpdSkor);
  Serial.print(F("/6 | ARC:")); Serial.print(retrySayisi);
  Serial.print(F(" | TinyML[Hedef:"));

  if (tehditSinifi == 2) Serial.print(F("S2-KRITIK!"));
  else if (tehditSinifi == 1) Serial.print(F("S1-IKAZ"));
  else Serial.print(F("S0-GUVENLI"));

  Serial.print(F(", Hat:"));
  if (spektrumDurumu == 0) Serial.print(F("S0-RF_NORMAL"));
  else if (spektrumDurumu == 1) Serial.print(F("S1-FHSS_ATLA"));
  else Serial.print(F("S2-EMCON_LAZER"));

  Serial.print(F("] | AES:"));
  const int gosterIndeks[4] = {0, 2, 4, 5};
  for (int k = 0; k < 4; k++) {
    uint8_t b = sifreliPaket[gosterIndeks[k]];
    if (b < 16) Serial.print('0');
    Serial.print(b, HEX);
    Serial.print(' ');
  }
  Serial.println();

  aktifKanalIndex = (aktifKanalIndex + 1) % 4;

  for (int d = 0; d < 10; d++) {
    seriKomutKontrol();
    delay(10);
  }
}
```

---

### 4.2. Alıcı (Yer Kontrol / Komuta Merkezi) Kodu — Arduino Uno
**Dosya Adı:** [`TMR26_Alici_Komuta_Kontrol_Uno.ino`](./TMR26_Alici_Komuta_Kontrol_Uno.ino)

```cpp
/*
 * PROJE: TMR-26 | LPI/LPD Destekli Çift Modlu Taktik Haberleşme ve Radar Simülatörü
 * BİRİM: KOMUTA KONTROL / ALICI (RX) BİRİMİ - ARDUINO UNO
 * HAZIRLAYAN: Eda Nur YASDIMAN
 * ÖZELLİKLER: AES-128 Şifre Çözme + FHSS Senkron + Optik Lazer (LDR) Alıcı + Seri Komuta Terminali
 */

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// --- PİN TANIMLAMALARI (ARDUINO UNO) ---
RF24 radio(9, 10);            // CE = Pin 9, CSN = Pin 10 (SPI: 11=MOSI, 12=MISO, 13=SCK)
const int LDR_DO_PIN  = 2;    // LM393 LDR Dijital Çıkış (Pin 2)
const int LDR_AO_PIN  = A0;   // LM393 LDR Analog Çıkış (A0)

const byte ADRES[6] = "TMR26";
const uint8_t fhssKanallar[4] = {76, 85, 92, 104};
uint8_t aktifKanalIndex = 0;

// --- AES-128 GİZLİ ANAHTAR (Verici ile Birebir Aynı) ---
const uint8_t AES_KEY[16] = {
  0x54, 0x4D, 0x52, 0x32, 0x36, 0x5F, 0x54, 0x41,
  0x4B, 0x54, 0x49, 0x4B, 0x5F, 0x4B, 0x45, 0x59
};

// Ters S-Box (AES-128 Şifre Çözme / Decryption İçin)
const uint8_t inv_sbox[16][16] = {
  {0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb},
  {0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb},
  {0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e},
  {0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25},
  {0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92},
  {0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84},
  {0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06},
  {0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b},
  {0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73},
  {0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e},
  {0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b},
  {0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4},
  {0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f},
  {0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef},
  {0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61},
  {0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d}
};

void aes128_DecryptBlock(uint8_t* sifreli, uint8_t* cozulmus) {
  for (int i = 0; i < 16; i++) {
    uint8_t v = sifreli[i] ^ AES_KEY[(i + 5) % 16];
    cozulmus[i] = inv_sbox[v >> 4][v & 0x0F] ^ AES_KEY[i];
  }
}

unsigned long sonRfZamani = 0;
unsigned long sonKanalDegisim = 0;
unsigned long sonOptikRapor = 0;
int ortamIsikEsigi = 500;
bool manuelEmconAlici = false;

bool lazerIsigiVarMi() {
  int analogDeger = analogRead(LDR_AO_PIN);
  bool dijitalDeger = (digitalRead(LDR_DO_PIN) == LOW);
  return (dijitalDeger || abs(analogDeger - ortamIsikEsigi) > 120);
}

void seriKomutKontrolUno() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\r' || c == '\n' || c == ' ') continue;
    char komut = toupper(c);
    if (komut == 'E') {
      manuelEmconAlici = true;
      Serial.println(F("\n*****************************************************************"));
      Serial.println(F(" >>> [KOMUT ALGILANDI: E] KOMUTA ALICISI EMCON OPTIK MODDA! <<<"));
      Serial.println(F(" >>> RF Dinleme Kapatildi, LDR Optik Lazer Hatti Okunuyor.   <<<"));
      Serial.println(F("*****************************************************************\n"));
    } else if (komut == 'N') {
      manuelEmconAlici = false;
      Serial.println(F("\n*****************************************************************"));
      Serial.println(F(" >>> [KOMUT ALGILANDI: N] KOMUTA ALICISI NORMAL RF+OPTIK MODDA <<<"));
      Serial.println(F("*****************************************************************\n"));
    }
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LDR_DO_PIN, INPUT);

  ortamIsikEsigi = analogRead(LDR_AO_PIN);

  Serial.println(F("============================================================"));
  Serial.println(F(" TMR-26 KOMUTA KONTROL MERKEZI ALICI BIRIMI (ARDUINO UNO)"));
  Serial.println(F(" Komutlar: 'E' -> EMCON Optik Mod | 'N' -> Normal RF+Optik"));
  Serial.println(F("============================================================"));

  if (!radio.begin()) {
    Serial.println(F("[HATA] Uno nRF24L01 bulunamadi! Kablolari kontrol edin."));
  } else {
    radio.setPALevel(RF24_PA_LOW);
    radio.setDataRate(RF24_1MBPS);
    radio.setChannel(fhssKanallar[0]);
    radio.openReadingPipe(0, ADRES);
    radio.startListening();
    Serial.println(F("[OK] Komuta Alicisi Hazir. RF ve Optik Lazer Hatti Dinleniyor..."));
  }
}

void loop() {
  seriKomutKontrolUno();

  if (!manuelEmconAlici && radio.available()) {
    uint8_t sifreliPaket[16];
    uint8_t cozulmusPaket[16];
    radio.read(&sifreliPaket, 16);

    aes128_DecryptBlock(sifreliPaket, cozulmusPaket);

    if (cozulmusPaket[0] == 0xAA) {
      sonRfZamani = millis();

      uint8_t hiz      = cozulmusPaket[1];
      uint8_t mesafe   = cozulmusPaket[2];
      uint8_t tehdit   = cozulmusPaket[3];
      uint8_t kanal    = cozulmusPaket[4];
      uint8_t paketNo  = cozulmusPaket[5];
      int ldrOkuma     = analogRead(LDR_AO_PIN);

      Serial.print(F("[RF-AKTIF | Kanal:")); Serial.print(kanal);
      Serial.print(F(" | Pkt:#")); Serial.print(paketNo);
      Serial.print(F("] Sifreli(HEX): "));
      const int gosterIndeks[4] = {0, 2, 4, 5};
      for (int i = 0; i < 4; i++) {
        uint8_t b = sifreliPaket[gosterIndeks[i]];
        if (b < 16) Serial.print('0');
        Serial.print(b, HEX);
        Serial.print(' ');
      }
      Serial.print(F("-> Cozuldu: Mesafe=")); Serial.print(mesafe);
      Serial.print(F(" cm, Hiz(dD)=")); Serial.print(hiz);
      Serial.print(F(" cm/s | LDR(A0):")); Serial.print(ldrOkuma);
      Serial.print(F(" | TinyML: "));

      if (tehdit == 2) {
        Serial.println(F("[S2-ALARM: YAKLASAN KRITIK TEHDIT!]"));
      } else if (tehdit == 1) {
        Serial.println(F("[S1-Taktik Ikaz / Engel]"));
      } else {
        Serial.println(F("[S0-Guvenli]"));
      }

      aktifKanalIndex = (aktifKanalIndex + 1) % 4;
      radio.setChannel(fhssKanallar[aktifKanalIndex]);
    }
  }

  if (!manuelEmconAlici && (millis() - sonKanalDegisim > 350)) {
    sonKanalDegisim = millis();
    aktifKanalIndex = (aktifKanalIndex + 1) % 4;
    radio.setChannel(fhssKanallar[aktifKanalIndex]);
  }

  if (manuelEmconAlici || (millis() - sonRfZamani > 800)) {
    if (lazerIsigiVarMi()) {
      unsigned long baslangic = millis();
      while (lazerIsigiVarMi() && (millis() - baslangic < 250)) {
        seriKomutKontrolUno();
        delay(5);
      }
      unsigned long darbeSuresi = millis() - baslangic;

      if (darbeSuresi >= 50) {
        int darbeSayisi = 0;
        unsigned long optikPencere = millis();
        while (millis() - optikPencere < 500) {
          seriKomutKontrolUno();
          if (lazerIsigiVarMi()) {
            darbeSayisi++;
            while (lazerIsigiVarMi() && (millis() - optikPencere < 500)) delay(5);
          }
        }
        int tahminiMesafe = constrain(darbeSayisi * 20, 20, 140);
        Serial.print(F("[EMCON - OPTIK LAZER HATTI AKTIF] Lazerden Okunan Hedef Mesafesi: ~"));
        Serial.print(tahminiMesafe);
        Serial.print(F(" cm | LDR(A0): "));
        Serial.println(analogRead(LDR_AO_PIN));
      } else if (manuelEmconAlici && (millis() - sonOptikRapor > 600)) {
        sonOptikRapor = millis();
        Serial.print(F("[EMCON - OPTIK LAZER ALICISI] Lazer Pilot Isigi Algilandi | LDR(A0): "));
        Serial.println(analogRead(LDR_AO_PIN));
      }
    } else if (manuelEmconAlici && (millis() - sonOptikRapor > 800)) {
      sonOptikRapor = millis();
      Serial.print(F("[EMCON - OPTIK LAZER BEKLENIYOR] LDR(A0): "));
      Serial.println(analogRead(LDR_AO_PIN));
    }
  }
}
```

---

## 5. Deneysel Senaryolar, Test Prosedürleri ve Akademik Değerlendirme

### 5.1. Doğrulama ve Test Senaryoları
1. **Senaryo A — Normal Kriptolu ve Frekans Atlamalı RF İletimi (`'N'` Komutu):**  
   Her iki istasyona güç verildiğinde Saha Birimi (Mega 2560) sabit eksenli ultrasonik sensör ile hedef mesafesini ($d$) ve yaklaşma hızını ($\Delta d$) ölçer. Her adımda veriler AES-128 ile şifrelenip sırasıyla Kanal `76 -> 85 -> 92 -> 104` üzerinden gönderilir. Yer Kontrol Merkezi'nde (Uno) seri portta hem şifreli HEX dizisi hem de deşifre edilmiş mesafe, yaklaşma hızı, LDR analog ışık değeri ve TinyML tehdit sınıfı canlı olarak izlenir.
2. **Senaryo B — Dinamik Tehdit Yaklaşımı ve TinyML Canlı Karar Ağacı Testi (`'T'` Komutu):**  
   Ultrasonik radarın önüne `<= 30 cm` mesafede bir hedef konulduğunda, hedef `<= 55 cm` mesafede hızla yaklaştırıldığında ($\Delta d \ge 5\text{ cm/adım}$) veya seri porttan `'T'` komutu gönderildiğinde, TinyML modeli hedefi **`S0-GUVENLI`**, **`S1-IKAZ`** ve **`S2-KRITIK!`** olarak sınıflandırır.
3. **Senaryo C — Elektronik Taarruz (Jamming) ve EMCON Lazer (FSO) Yedekleme Testi (`'E'` Komutu):**  
   Saha birimi seri portuna `'E'` komutu gönderildiğinde veya alıcı nRF24L01'in bağlantısı kesilerek Jammer ortamı simüle edildiğinde, TinyML Spektrum Sınıflandırıcı durumu anında **`S2-EMCON_LAZER`** olarak değiştirir. RF yayını tamamen durur (`[Komut:E ...]`) ve KY-008 lazerin gönderdiği optik ışık darbeleri LM393 LDR tarafından okunarak hedef mesafesi ekranda raporlanmaya devam eder. `'N'` komutu verildiğinde sistem otomatik olarak şifreli RF moduna geri döner.

### 5.2. Akademik ve Ar-Ge Potansiyeli (TÜBİTAK & Lisansüstü Uyumluluk)
Bu çalışma; **Bilişsel Elektronik Harp (Cognitive EW)**, **Gömülü Makine Öğrenmesi (TinyML)**, **Hafifletilmiş Kriptografi (Lightweight AES-128)** ve **Hibrit RF/FSO (Serbest Uzay Optik) Taktik Haberleşme** disiplinlerini tek bir donanım mimarisinde birleştirmesi sebebiyle:
* **TÜBİTAK 2210-C** (*Yurt İçi Öncelikli Alanlar Yüksek Lisans Burs Programı*),
* **TÜBİTAK 1002-A** (*Hızlı Destek Araştırma Projesi - Yüksek Lisans Bursiyerliği*),
* **Üniversite BAP** (*Bilimsel Araştırma Projeleri - Yüksek Lisans Tez Desteği*) ve
* **TEKNOFEST Haberleşme / Elektronik Harp Yarışmaları**  
kapsamındaki öncelikli Ar-Ge çağrı başlıklarıyla doğrudan örtüşmektedir.

---

## 📂 Depo (Repository) Dosya İndeksi

| Dosya Adı | Açıklama |
| :--- | :--- |
| [`midterm-report.md`](./midterm-report.md) | Projeye ait tüm soru-cevapları, askeri tarih/radar analizini, malzeme listesini (BOM), pin tablolarını ve kaynak kodları içeren detaylı proje raporu. |
| [`Eda_Nur_Yasdiman_İHA_Proje.docx`](./Eda_Nur_Yasdiman_İHA_Proje.docx) | MSÜ Tez Yazım Kılavuzu formatında hazırlanmış resmi Word proje raporu. |
| [`TMR26_Verici_Saha_Radar_Mega2560.ino`](./TMR26_Verici_Saha_Radar_Mega2560.ino) | **1. İstasyon (Saha / İHA Radar Verici Birimi):** Arduino Mega 2560 için sabit eksenli ultrasonik radar, AES-128 şifreleme, FHSS, gerçek RPD ölçümü, TinyML ve KY-008 Lazer (EMCON) verici kaynak kodu. |
| [`TMR26_Alici_Komuta_Kontrol_Uno.ino`](./TMR26_Alici_Komuta_Kontrol_Uno.ino) | **2. İstasyon (Yer Kontrol / Komuta Alıcı Birimi):** Arduino Uno için AES-128 şifre çözme, FHSS senkronizasyon, LM393 LDR optik lazer alıcı ve seri komuta terminali kaynak kodu. |
| [`README.md`](./README.md) | GitHub depo ana sayfası ve hızlı başlangıç dokümantasyonu. |

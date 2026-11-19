# 🛡️ TMR-26: LPI/LPD Destekli, TinyML Tabanlı Çift Modlu (RF & FSO Lazer) Taktik Haberleşme ve Bilişsel Radar Simülatörü

**Hazırlayan:** Eda Nur YASDIMAN  
**Anabilim Dalı / Ders:** Askerî Elektronik Sistemleri Ana Bilim Dalı — İHA Teknolojileri Dersi  
**Detaylı Ara Dönem Raporu:** 👉 [**`midterm-report.md`**](./midterm-report.md)

---

## 📂 Proje Dosyaları (`midterm-project`)

| Dosya Adı | Açıklama |
| :--- | :--- |
| 📄 [**`midterm-report.md`**](./midterm-report.md) | **Ana Ara Dönem Proje Raporu:** Projenin amacı ve hedefi, askeri tarihteki örnekleri (*Lichtsprecher 80, Hedy Lamarr FHSS, EMCON, TASMUS/Link-16*), radar sistemlerindeki karşılığı (*Sabit Eksenli Menzil-Hız Tespiti, LPI/LPD, Bilişsel Radar, Clutter/MTI*), tam malzeme listesi (BOM), pin bağlantı haritaları ve güncel kaynak kodları. |
| 📘 [**`Eda_Nur_Yasdiman_İHA_Proje.docx`**](./Eda_Nur_Yasdiman_İHA_Proje.docx) | **MSÜ Tez Yazım Kılavuzu Formatında Proje Raporu (Word):** Denklemler, yüksek çözünürlüklü mimari/deneysel grafikler, donanım tabloları ve DOI/ISBN eksiksiz kaynakça içeren resmi proje raporu. |
| 📡 [**`TMR26_Verici_Saha_Radar_Mega2560.ino`**](./TMR26_Verici_Saha_Radar_Mega2560.ino) | **Saha / İHA Radar Verici Birimi (Arduino Mega 2560):** Sabit eksenli HC-SR04 + STM8S103 mesafe ve yaklaşma hızı ($\Delta d$) ölçümü, AES-128 şifreleme, 4 kanallı FHSS frekans atlama (`76, 85, 92, 104`), dinleme modlu gerçek RPD spektrum taraması (`0–6`), gömülü TinyML karar ağacı, KY-008 Lazer (EMCON/FSO) vericisi ve canlı seri port komut kontrolü (`E`, `N`, `T`). |
| 🖥️ [**`TMR26_Alici_Komuta_Kontrol_Uno.ino`**](./TMR26_Alici_Komuta_Kontrol_Uno.ino) | **Yer Kontrol / Komuta Alıcı Birimi (Arduino Uno):** AES-128 şifre çözme, FHSS kanal senkronizasyonu, 4-pinli LM393 LDR (`DO: Pin 2`, `AO: A0`) optik lazer darbe alıcısı ve gerçek zamanlı USB-UART seri komuta terminali (`E`, `N` komut destekli). |

---

## ⌨️ Seri Port (Serial Monitor - 9600 Baud) Etkileşimli Komutları

Sistem çalışırken Arduino IDE **Serial Monitor (9600 baud)** üzerinden aşağıdaki harfleri yazıp **Enter** tuşuna basarak modlar arasında anında geçiş yapabilirsiniz:

* **`N` (Normal Çift Modlu Çalışma):** 2,4 GHz AES-128 şifreli RF + 4 kanallı FHSS frekans atlama ve aktif lazer pilot hattı birlikte çalışır.
* **`E` (Manuel EMCON / Radyo Sessizliği & Jammer Testi):** RF vericisi tamamen susturulur (`RF KAPALI`); hedef mesafe verisi sadece **KY-008 Optik Lazer (FSO)** ışık darbeleriyle karşıdaki **LM393 LDR** alıcıya iletilir.
* **`T` (TinyML Otomatik Karar Ağacı Testi):** Ultrasonik sensöre el yaklaştırmaya gerek kalmadan `135 cm -> 95 cm -> 68 cm -> 45 cm -> 24 cm -> 16 cm` senaryolarını sırayla simüle ederek TinyML karar ağacının **`S0-GUVENLI`**, **`S1-IKAZ`** ve **`S2-KRITIK!`** sınıflarını canlı olarak doğrular.

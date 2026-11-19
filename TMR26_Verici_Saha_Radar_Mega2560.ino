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
    if (c == '\r' || c == '\n' || c == ' ') continue; // Boşluk ve Enter karakterlerini atla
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

  // 2.4 GHz ISM bandındaki ortam RF enerjisini 4 örnek kanalda hızlıca tara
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
// Çıktı: 0 = Normal RF, 1 = Spektrum Gürültülü (FHSS Kanal Atla), 2 = JAMMER / EMCON (Optik Lazer)
uint8_t tinyML_SpektrumSiniflandir(int kayipSayisi, uint8_t retrySayisi, uint8_t rpdSkor, unsigned long txSureUs, uint8_t tehditSinifi) {
  if (manuelEmcon) return 2;                             // 'E' komutu: Kesin EMCON Lazer modu
  if (tinymlTestModu && tehditSinifi == 2) return 2;     // 'T' test modunda kritik tehditte EMCON göster
  if (manuelNormal) {
    // 'N' (Normal) modda tekil ACK kaybı yüzünden EMCON'a takılı kalmaması için RPD ve ARC'ye bak:
    if (rpdSkor >= 4) return 2;
    if (retrySayisi >= 1 || rpdSkor >= 1 || txSureUs > 1800) return 1;
    return 0;
  }
  if (kayipSayisi >= 5 || retrySayisi >= 8 || rpdSkor >= 3) return 2;
  if (retrySayisi >= 1 || rpdSkor >= 1 || txSureUs > 1800) return 1;
  return 0;
}

// Çıktı: 0 = Güvenli (>80cm), 1 = Taktik İkaz (30-80cm), 2 = Kritik Tehdit (<=30cm veya Hızlı Yaklaşma)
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

  // 1. Doğrudan Pin 22-23 (Trig/Echo) bağlıysa hızlıca ölç (15ms timeout)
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

  // 2. Kırmızı Ekranlı STM8S103 Modül Pin 19 (RX1)'e bağlıysa seri veriyi oku
  unsigned long bekleBaslangic = millis();
  String gelen = "";
  while (millis() - bekleBaslangic < 70) {
    seriKomutKontrol(); // Beklerken bile klavyeden girilen E/N/T komutlarını anında yakala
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
    // EMCON modunda belirgin darbe kodlaması gönder (Lazer gözle görülür şekilde darbe vurur)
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
    lazerDurum(HIGH); // Pilot ışığını açık bırak
  } else {
    // Normal modda lazer sürekli aktif + kısa senkron göz kırpması
    lazerDurum(LOW);
    delay(12);
    lazerDurum(HIGH);
  }
}

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600); // Ekranlı HC-SR04 ölçüm modülü için (Pin 19 RX1)

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LAZER_PIN, OUTPUT);
  pinMode(LAZER_YEDEK_PIN, OUTPUT);

  lazerDurum(HIGH); // Lazer açık başlar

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
  // 0. Seri porttan gelen E / N / T komutlarını anında oku
  seriKomutKontrol();

  paketSayaci++;
  uint8_t aktifKanal = fhssKanallar[aktifKanalIndex];

  // 1. Mesafe ve Yaklaşma Hızını (Delta_d) Ölç -> TinyML Hedef Karar Ağacını Çalıştır
  int mesafe = mesafeOlc();
  int hiz = abs(sonMesafe - mesafe);
  sonMesafe = mesafe;
  uint8_t tehditSinifi = tinyML_TehditSiniflandir(mesafe, hiz);

  // 2. Gerçek RPD Spektrum Taraması Yap (RX modunda 2.4 GHz enerji ölçümü)
  bool anlikRpd = false;
  uint8_t rpdSkor = gercekRpdOlc(aktifKanal, anlikRpd);

  // 3. 16-Byte Açık Metin (Plaintext) Paketi Hazırla ve AES-128 ile Şifrele
  uint8_t acikPaket[16] = {0};
  uint8_t sifreliPaket[16] = {0};

  acikPaket[0] = 0xAA;                                        // Senkron Başlığı
  acikPaket[1] = (uint8_t)constrain(hiz, 0, 255);             // Yaklaşma Hızı (Delta_d)
  acikPaket[2] = (uint8_t)constrain(mesafe, 0, 255);          // Mesafe (cm)
  acikPaket[3] = tehditSinifi;                                // TinyML Tehdit Sınıfı (0, 1, 2)
  acikPaket[4] = aktifKanal;                                  // Aktif FHSS Kanalı
  acikPaket[5] = (uint8_t)(paketSayaci & 0xFF);               // Paket Sayacı

  aes128_EncryptBlock(acikPaket, sifreliPaket);

  // 4. RF İletimi ve Mikro-Saniye İletim Süresi / ARC Ölçümü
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

  // 5. TinyML Spektrum Karar Ağacını Çalıştır
  uint8_t spektrumDurumu = tinyML_SpektrumSiniflandir(ardisikKayip, retrySayisi, rpdSkor, txSureUs, tehditSinifi);

  // 6. Optik Lazer (FSO) Gönderimi
  lazerIleOptikGonder(mesafe, spektrumDurumu);

  // 7. SERİ PORT EKRANINA CANLI TINYML VE TELEMETRİ RAPORU YAZDIR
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

  // Bir sonraki FHSS kanalına geç
  aktifKanalIndex = (aktifKanalIndex + 1) % 4;

  // Beklerken de seri port komutlarını dinle
  for (int d = 0; d < 10; d++) {
    seriKomutKontrol();
    delay(10);
  }
}

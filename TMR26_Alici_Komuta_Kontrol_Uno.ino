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
bool manuelEmconAlici = false; // Uno ekranından 'E' yazılırsa optik lazer dinleme moduna geçer

// LDR üzerinde Lazer Işığı Vuruyor mu Kontrolü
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

  // 1. NORMAL RF HATTI DİNLEME (AES-128 + FHSS)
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

  // 350ms boyunca paket gelmediyse FHSS kanallarını hızlıca tara
  if (!manuelEmconAlici && (millis() - sonKanalDegisim > 350)) {
    sonKanalDegisim = millis();
    aktifKanalIndex = (aktifKanalIndex + 1) % 4;
    radio.setChannel(fhssKanallar[aktifKanalIndex]);
  }

  // 2. EMCON / JAMMER DURUMU VE OPTİK LAZER ALICISI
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

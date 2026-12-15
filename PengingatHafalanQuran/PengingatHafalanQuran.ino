/*
 * Video YouTube (Short): https://youtube.com/shorts/tJzk6Xqp8hE
 * Channel: Sagalana — https://www.youtube.com/@sagalana8347
 */

// Pengingat Hafalan Al-Qur'an — ESP32 + DFPlayer Mini + 3 tombol + LCD 16x2 I2C
//
// Cara kerja:
//  - Audio tiap ayat direkam/disimpan sebagai file MP3 di kartu microSD
//    DFPlayer, folder "01": 001.mp3 = ayat 1, 002.mp3 = ayat 2, dst.
//  - ESP32 memutar audio ayat lewat DFPlayer Mini; LCD menampilkan nomor
//    ayat dan status (Putar / Ulangi / Selesai).
//  - Tombol BERIKUTNYA: pindah ke ayat berikutnya (mentok di ayat terakhir).
//  - Tombol SEBELUMNYA: kembali ke ayat sebelumnya (mentok di ayat 1).
//  - Tombol ULANGI: mode ulangi ON/OFF — kalau ON, ayat yang sama diputar
//    berulang sampai tombol ditekan lagi; kalau OFF, ayat diputar sekali
//    lalu berhenti di akhir (LCD "Selesai").
//  - Semua tombol INPUT_PULLUP, aktif LOW, dengan debounce 50 ms.
//
// Wiring:
//  - DFPlayer Mini : RX <- GPIO17 (TX2 ESP32), TX -> GPIO16 (RX2 ESP32),
//    VCC -> VIN 5V, GND -> GND, speaker 3W 4 ohm ke SPK1/SPK2,
//    microSD FAT32 berisi folder "01" (001.mp3 dst.)
//  - LCD 16x2 I2C (0x27) : SDA -> GPIO21, SCL -> GPIO22, VCC -> VIN 5V
//  - Tombol berikutnya : GPIO14 -> GND
//  - Tombol sebelumnya : GPIO27 -> GND
//  - Tombol ulangi     : GPIO26 -> GND
//
// Library yang dibutuhkan (semua tersedia di Library Manager):
//  - DFRobotDFPlayerMini 1.0.6, LiquidCrystal_I2C 1.1.2.
// Compile: arduino-cli compile --fqbn esp32:esp32:esp32 PengingatHafalanQuran

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DFRobotDFPlayerMini.h>

// ---------- KONFIGURASI ----------
#define PIN_TOMBOL_BERIKUTNYA 14  // ayat berikutnya, aktif LOW
#define PIN_TOMBOL_SEBELUMNYA 27  // ayat sebelumnya, aktif LOW
#define PIN_TOMBOL_ULANGI 26      // mode ulangi ON/OFF, aktif LOW
#define DFPLAYER_RX 16            // ESP32 RX2 <- DFPlayer TX
#define DFPLAYER_TX 17            // ESP32 TX2 -> DFPlayer RX
#define ALAMAT_LCD 0x27           // alamat I2C LCD 16x2
#define JUMLAH_AYAT 10            // file 001.mp3 .. 010.mp3 di folder 01
#define FOLDER_AYAT 1             // folder "01" di kartu microSD
#define VOLUME_SUARA 25           // 0..30
#define WAKTU_DEBOUNCE_MS 50      // debounce tombol, milidetik

LiquidCrystal_I2C lcd(ALAMAT_LCD, 16, 2);
DFRobotDFPlayerMini dfplayer;

int ayatSekarang = 1;          // 1..JUMLAH_AYAT
bool modeUlangi = false;       // true = ayat diputar berulang
bool sedangPutar = false;      // true = audio sedang diputar
unsigned long tekanTerakhirBerikutnya = 0;
unsigned long tekanTerakhirSebelumnya = 0;
unsigned long tekanTerakhirUlangi = 0;

// ---------- TAMPILAN LCD ----------
// Baris 1: "Ayat 3/10" — Baris 2: status Putar / Ulangi / Selesai.
void tampilkanLayar() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ayat ");
  lcd.print(ayatSekarang);
  lcd.print("/");
  lcd.print(JUMLAH_AYAT);
  lcd.setCursor(0, 1);
  if (modeUlangi) {
    lcd.print("Ulangi ON");
  } else if (sedangPutar) {
    lcd.print("Putar...");
  } else {
    lcd.print("Selesai");
  }
}

// ---------- PUTAR AYAT ----------
// Kalau mode ulangi ON, file di-loop; kalau OFF, diputar sekali.
void putarAyat(int nomorAyat) {
  if (nomorAyat < 1) nomorAyat = 1;
  if (nomorAyat > JUMLAH_AYAT) nomorAyat = JUMLAH_AYAT;
  ayatSekarang = nomorAyat;
  if (modeUlangi) {
    dfplayer.loop(ayatSekarang);
  } else {
    dfplayer.playFolder(FOLDER_AYAT, ayatSekarang);
  }
  sedangPutar = true;
  tampilkanLayar();
}

// ---------- TOMBOL ----------
// True hanya saat tombol ditekan (transisi HIGH->LOW) dan debounce lolos.
bool tombolDitekan(int pin, unsigned long &waktuTerakhir) {
  if (digitalRead(pin) != LOW) return false;
  unsigned long sekarang = millis();
  if (sekarang - waktuTerakhir < WAKTU_DEBOUNCE_MS) return false;
  waktuTerakhir = sekarang;
  return true;
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, DFPLAYER_RX, DFPLAYER_TX);

  pinMode(PIN_TOMBOL_BERIKUTNYA, INPUT_PULLUP);
  pinMode(PIN_TOMBOL_SEBELUMNYA, INPUT_PULLUP);
  pinMode(PIN_TOMBOL_ULANGI, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Pengingat");
  lcd.setCursor(0, 1);
  lcd.print("Hafalan Quran");

  if (!dfplayer.begin(Serial2)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("DFPlayer gagal!");
    lcd.setCursor(0, 1);
    lcd.print("Cek kabel/SD");
    Serial.println("DFPlayer tidak merespons — cek kabel RX/TX dan kartu SD.");
    while (true) delay(1000);  // berhenti: tanpa DFPlayer alat tidak berguna
  }
  dfplayer.volume(VOLUME_SUARA);
  Serial.println("DFPlayer siap.");
  delay(1500);
  putarAyat(1);
}

void loop() {
  // Tombol BERIKUTNYA: maju satu ayat, mentok di ayat terakhir.
  if (tombolDitekan(PIN_TOMBOL_BERIKUTNYA, tekanTerakhirBerikutnya)) {
    if (ayatSekarang < JUMLAH_AYAT) putarAyat(ayatSekarang + 1);
  }

  // Tombol SEBELUMNYA: mundur satu ayat, mentok di ayat 1.
  if (tombolDitekan(PIN_TOMBOL_SEBELUMNYA, tekanTerakhirSebelumnya)) {
    if (ayatSekarang > 1) putarAyat(ayatSekarang - 1);
  }

  // Tombol ULANGI: saklar mode ulangi; putar ulang ayat yang sama.
  if (tombolDitekan(PIN_TOMBOL_ULANGI, tekanTerakhirUlangi)) {
    modeUlangi = !modeUlangi;
    putarAyat(ayatSekarang);
  }

  // DFPlayer memberitahu saat file selesai diputar (tanpa mode ulangi).
  if (dfplayer.available()) {
    if (dfplayer.readType() == DFPlayerPlayFinished) {
      sedangPutar = false;
      tampilkanLayar();
    }
  }
}

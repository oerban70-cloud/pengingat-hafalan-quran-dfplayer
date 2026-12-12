# Pengingat Hafalan Al-Qur'an — ESP32 + DFPlayer Mini + 3 Tombol + LCD I2C

Lagi hafalan, ayatnya mendadak hilang di tengah jalan? Alat kecil ini
mengingatkanmu ayat berikutnya: audio ayat diputar dari kartu microSD,
nomor ayat tampil di LCD, dan tombol ulangi memutar ayat yang sama
berulang kali sampai hafal.

Video penjelasan (60 detik):
https://youtube.com/shorts/tJzk6Xqp8hE

## Komponen

| Bagian | Keterangan |
|---|---|
| ESP32 DevKit | Otak alat |
| DFPlayer Mini | Pemutar MP3 (kartu microSD) |
| Speaker 3W 4Ω | Suara ayat |
| LCD 16x2 I2C (0x27) | Tampil nomor ayat + status |
| Tombol (3x) | Berikutnya, sebelumnya, ulangi |
| Adaptor USB 5V 2A | Catu daya |

## Wiring

| Dari | Ke |
|---|---|
| LCD SDA / SCL | ESP32 GPIO21 / GPIO22 (bus I2C) |
| LCD VCC | ESP32 VIN 5V |
| DFPlayer RX | ESP32 GPIO17 (TX2) |
| DFPlayer TX | ESP32 GPIO16 (RX2) |
| DFPlayer VCC | ESP32 VIN 5V |
| DFPlayer SPK1 / SPK2 | Speaker 3W 4Ω |
| Tombol berikutnya | ESP32 GPIO14 -> GND (aktif LOW) |
| Tombol sebelumnya | ESP32 GPIO27 -> GND (aktif LOW) |
| Tombol ulangi | ESP32 GPIO26 -> GND (aktif LOW) |
| Semua GND | Digabung ke rel GND |

## Cara kerja

1. Audio tiap ayat disimpan sebagai file MP3 di kartu microSD DFPlayer,
   folder `01`: `001.mp3` = ayat 1, `002.mp3` = ayat 2, sampai `010.mp3`.
   Isi file dengan rekaman ayat (rekam sendiri atau pakai rekaman yang
   lisensinya bebas).
2. Saat dinyalakan, alat langsung memutar ayat 1 dan LCD menampilkan
   "Ayat 1/10" + status "Putar...".
3. Tombol **berikutnya** pindah ke ayat berikutnya, tombol **sebelumnya**
   kembali satu ayat (mentok di ayat 1 dan ayat terakhir).
4. Tombol **ulangi** menyalakan/mematikan mode ulangi: kalau ON, ayat yang
   sama diputar berulang (LCD "Ulangi ON") sampai tombol ditekan lagi;
   kalau OFF, ayat diputar sekali lalu LCD menampilkan "Selesai".
5. Semua tombol memakai INPUT_PULLUP (aktif LOW) dengan debounce 50 ms.

## Konfigurasi

Ubah di bagian atas sketch `PengingatHafalanQuran.ino`:

- `JUMLAH_AYAT` (10) — jumlah file ayat di folder `01`
- `FOLDER_AYAT` (1) — folder di kartu microSD
- `VOLUME_SUARA` (25) — volume 0..30
- `PIN_TOMBOL_BERIKUTNYA` (14), `PIN_TOMBOL_SEBELUMNYA` (27),
  `PIN_TOMBOL_ULANGI` (26)

## Skema

![Skema](schematic.png)

## Compile (terverifikasi)

- `arduino-cli compile --fqbn esp32:esp32:esp32 PengingatHafalanQuran`
- ESP32 core 4.0.0, arduino-cli 1.6.0
- Sketch: 317.349 byte (24% flash), RAM 24.672 byte (7%)
- Library: DFRobotDFPlayerMini 1.0.6, LiquidCrystal_I2C 1.1.2
  (file ZIP-nya ada di folder `libraries/`)

## Lisensi

MIT — lihat file LICENSE.

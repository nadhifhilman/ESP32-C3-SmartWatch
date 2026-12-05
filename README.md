# ⌚ ESP32-C3 SmartWatch dengan RoboEyes

Proyek smartwatch berbasis **ESP32-C3** dan layar **OLED SSD1306 (128x64)** yang terintegrasi dengan aplikasi smartphone melalui Bluetooth Low Energy (BLE) menggunakan library `ChronosESP32`. Dilengkapi dengan mode *idle* animasi ekspresi mata robot interaktif (`RoboEyes`) serta animasi tidur.

## ✨ Fitur Utama
- **Sinkronisasi Waktu & Baterai HP:** Menampilkan jam digital 24-jam, status koneksi BLE, serta persentase baterai ponsel secara *real-time*.
- **Notifikasi Pintar (Pop-up & Riwayat):** Menampilkan *pop-up* otomatis selama 6 detik saat ada pesan/notifikasi masuk, serta halaman khusus untuk melihat notifikasi terakhir.
- **Animasi Interaktif (RoboEyes & Sleep Mode):**
  - **RoboEyes:** Ekspresi mata robot yang berkedip dan bergerak otomatis.
  - **Mode Tidur:** Animasi mata tertutup dengan efek huruf `Z` melayang.
- **Auto-Animation Mode:** Beralih otomatis ke mode animasi apabila tidak ada interaksi tombol selama 10 detik.
- **Kontrol 2 Tombol Fisik:** Navigasi halaman, menutup *pop-up*, dan mengganti mode animasi dengan sistem *debounce*.

## 🛠️ Komponen yang Dibutuhkan
- 1x **ESP32-C3** (contoh: ESP32-C3 SuperMini / DevKitM-1)
- 1x **OLED Display 0.96" / 1.3" SSD1306** (128x64, I2C, alamat `0x3C`)
- 2x **Push Button** (Tactile Switch)
- Kabel jumper & breadboard

## 🔌 Diagram Skematik (ASCII Wiring)

```text
                   +-----------------------+
                   |       ESP32-C3        |
                   |     (SuperMini)       |
                   |                       |
   +---------------+ 3V3               GND +---------------+-------+
   |               |                       |               |       |
   |   +-----------+ GPIO 7 (SDA)          |               |       |
   |   |   +-------+ GPIO 6 (SCL)          |               |       |
   |   |   |       |                       |               |       |
   |   |   |       |                GPIO 3 +-------[ BTN 1 ]-------+
   |   |   |       |                       |      (Navigasi)       |
   |   |   |       |                       |                       |
   |   |   |       |                GPIO 2 +-------[ BTN 2 ]-------+
   |   |   |       |                       |      (Animasi)        |
   |   |   |       +-----------------------+                       |
   |   |   |                                                       |
   |   |   +-------+-------+-------+                               |
   |   +-----------|-------|---+   |                               |
   +-----------|---|---+   |   |   |                               |
               |   |   |   |   |   |                               |
             +-----------------------+                             |
             | GND VCC SCL SDA       |                             |
             |                       |                             |
             |     OLED SSD1306      |                             |
             |       (128x64)        |                             |
             +-----------------------+                             |
```

## 📚 Library Arduino yang Diperlukan
Pastikan library berikut sudah terpasang melalui **Arduino Library Manager**:
1. `Adafruit GFX Library`
2. `Adafruit SSD1306`
3. `ChronosESP32` (oleh fbiego)
4. `FluxGarage RoboEyes`

## 🎮 Cara Penggunaan
1. **Upload Kode:** Buka file `.ino` di Arduino IDE, pilih board **ESP32C3 Dev Module**, pastikan opsi *USB CDC On Boot* sesuai kebutuhan board Anda, lalu klik **Upload**.
2. **Koneksi ke Smartphone:** Unduh aplikasi **Chronos** di smartphone, aktifkan Bluetooth, lalu hubungkan ke perangkat bernama **`C3 SmartWatch`**.
3. **Kontrol Tombol:**
   - **Tombol 1 (`GPIO 3`):** Berpindah antara tampilan **Jam** dan **Notifikasi Terakhir**, menutup *pop-up* notifikasi, atau keluar dari mode animasi kembali ke tampilan jam.
   - **Tombol 2 (`GPIO 2`):** Langsung masuk ke mode animasi dan berganti antara animasi **RoboEyes** dan **Animasi Tidur**.
```[cite: 1]

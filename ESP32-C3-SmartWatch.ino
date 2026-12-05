
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ChronosESP32.h>
#include <FluxGarage_RoboEyes.h>

// =====================================
// KONFIGURASI PIN
// =====================================

#define I2C_SDA 7
#define I2C_SCL 6

#define BTN_PIN 3
#define BTN_ANIMASI 2

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// =====================================
// OLED DAN ROBO EYES
// =====================================

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

RoboEyes<Adafruit_SSD1306> roboEyes(display);

// =====================================
// CHRONOS SMARTWATCH
// =====================================

ChronosESP32 watch("C3 SmartWatch");

// =====================================
// MODE TAMPILAN
// =====================================

// 0 = Smartwatch
// 1 = Animasi

int modeTampilan = 0;

// Halaman smartwatch
// 0 = Jam
// 1 = Notifikasi

int halaman = 0;

// Jenis animasi
// 0 = RoboEyes
// 1 = Tidur

int modeAnimasi = 0;

// =====================================
// PUSH BUTTON GPIO 3
// =====================================

bool lastBtnState = HIGH;
bool stableBtnState = HIGH;

unsigned long lastBtnTime = 0;

// =====================================
// PUSH BUTTON GPIO 2
// =====================================

bool lastAnimReading = HIGH;
bool stableAnimState = HIGH;

unsigned long lastAnimBtnTime = 0;

// Debounce
const unsigned long debounceDelay = 40;

// =====================================
// SISTEM AUTO ANIMASI
// =====================================

unsigned long lastWatchInteraction = 0;

const unsigned long waktuAutoAnimasi = 10000;

// =====================================
// VARIABEL NOTIFIKASI
// =====================================

String notifApp = "Belum ada";

String notifPesan =
  "Tidak ada notifikasi masuk.";

bool adaPopUp = false;

unsigned long waktuPopUp = 0;

// =====================================
// ANIMASI TIDUR
// =====================================

unsigned long lastSleepFrame = 0;

const unsigned long sleepInterval = 100;

int posisiZ = 0;
int arahZ = 1;

int posisiZ2 = 0;
int arahZ2 = 1;

// =====================================
// CALLBACK NOTIFIKASI CHRONOS
// =====================================

void onNotification(Notification notification) {

  Serial.println("Notif dari: " + notification.app);

  notifApp = notification.app;

  notifPesan =
    notification.title + ": " + notification.message;

  adaPopUp = true;

  waktuPopUp = millis();

}

// =====================================
// FUNGSI PUSH BUTTON
// =====================================

void bacaTombol() {

  // ---------------------------------
  // TOMBOL GPIO 3
  // ---------------------------------

  bool reading = digitalRead(BTN_PIN);

  if (reading != lastBtnState) {
    lastBtnTime = millis();
  }

  if (millis() - lastBtnTime > debounceDelay) {

    if (reading != stableBtnState) {

      stableBtnState = reading;

      if (stableBtnState == LOW) {

        // Reset timer aktivitas smartwatch
        lastWatchInteraction = millis();

        // Jika sedang animasi, kembali ke smartwatch
        if (modeTampilan == 1) {

          modeTampilan = 0;

          Serial.println("Kembali ke Smartwatch");

        }

        else {

          // Tutup popup jika ada
          if (adaPopUp) {

            adaPopUp = false;

          }

          else {

            // Pindah halaman jam / notifikasi
            halaman = (halaman + 1) % 2;

          }

        }

      }

    }

  }

  lastBtnState = reading;


  // ---------------------------------
  // TOMBOL GPIO 2
  // ---------------------------------

  bool animReading = digitalRead(BTN_ANIMASI);

  if (animReading != lastAnimReading) {
    lastAnimBtnTime = millis();
  }

  if (millis() - lastAnimBtnTime > debounceDelay) {

    if (animReading != stableAnimState) {

      stableAnimState = animReading;

      if (stableAnimState == LOW) {

        // Ganti jenis animasi
        modeAnimasi = (modeAnimasi + 1) % 2;

        // Langsung masuk mode animasi
        modeTampilan = 1;

        // Reset animasi tidur
        posisiZ = 0;
        posisiZ2 = 0;

        lastSleepFrame = 0;

        Serial.print("Animasi: ");

        if (modeAnimasi == 0) {
          Serial.println("ROBO EYES");
        }

        else {
          Serial.println("TIDUR");
        }

      }

    }

  }

  lastAnimReading = animReading;

}

// =====================================
// ANIMASI TIDUR
// =====================================

void animasiTidur() {

  if (millis() - lastSleepFrame < sleepInterval) {
    return;
  }

  lastSleepFrame = millis();

  display.clearDisplay();

  // Mata tertutup
  display.drawLine(25, 34, 48, 34, SSD1306_WHITE);
  display.drawLine(25, 35, 48, 35, SSD1306_WHITE);

  display.drawLine(78, 34, 101, 34, SSD1306_WHITE);
  display.drawLine(78, 35, 101, 35, SSD1306_WHITE);

  // Mulut kecil
  display.drawPixel(63, 43, SSD1306_WHITE);

  // Tulisan Z pertama
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(78, 12 + posisiZ);
  display.print("Z");

  // Tulisan Z kedua
  display.setTextSize(2);

  display.setCursor(91, 5 + posisiZ2);
  display.print("Z");

  // Gerakan Z pertama
  posisiZ += arahZ;

  if (posisiZ >= 5 || posisiZ <= -3) {
    arahZ = -arahZ;
  }

  // Gerakan Z kedua
  posisiZ2 += arahZ2;

  if (posisiZ2 >= 7 || posisiZ2 <= -4) {
    arahZ2 = -arahZ2;
  }

  display.display();

}

// =====================================
// FUNGSI TAMPILAN SMARTWATCH
// BAGIAN INI MEMPERTAHANKAN KODE KEDUA
// =====================================

void tampilHalamanJam() {

  // Bar Status Atas
  display.setTextSize(1);

  display.setCursor(0, 0);

  display.print(
    watch.isConnected() ? "BLE: Konek" : "BLE: Putus"
  );

  display.setCursor(85, 0);

  display.print("HP:");

  display.print(watch.getPhoneBattery());

  display.print("%");

  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Format Jam 2 Digit
  char waktuStr[6];

  sprintf(
    waktuStr,
    "%02d:%02d",
    watch.getHourC(),
    watch.getMinute()
  );

  // Jam Utama
  display.setTextSize(3);

  display.setCursor(18, 26);

  display.print(waktuStr);

}


void tampilHalamanNotif() {

  display.setTextSize(1);

  display.setCursor(0, 0);

  display.print("Notifikasi Terakhir");

  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 14);

  display.print("App: " + notifApp);

  display.setCursor(0, 26);

  display.println(notifPesan.substring(0, 60));

}


void tampilPopUpNotif() {

  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(6, 4);

  display.print("PESAN BARU (" + notifApp + ")");

  display.drawLine(0, 14, 128, 14, SSD1306_WHITE);

  display.setCursor(6, 18);

  display.println(notifPesan.substring(0, 50));

}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  // Push button
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(BTN_ANIMASI, INPUT_PULLUP);

  // I2C OLED
  Wire.begin(I2C_SDA, I2C_SCL);

  // Inisialisasi OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED gagal terdeteksi!");

    while (true);

  }

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(15, 25);

  display.println("Memulai Jam C3...");

  display.display();

  // Inisialisasi RoboEyes
  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 100);

  roboEyes.setAutoblinker(ON, 3, 2);

  roboEyes.setIdleMode(ON, 2, 2);

  roboEyes.setMood(DEFAULT);

  roboEyes.setPosition(DEFAULT);

  // Inisialisasi BLE Chronos
  watch.setNotificationCallback(onNotification);

  watch.begin();

  watch.set24Hour(true);

  // Mulai timer aktivitas
  lastWatchInteraction = millis();

  Serial.println("SMARTWATCH C3 READY");

}

// =====================================
// LOOP UTAMA
// =====================================

void loop() {

  // Chronos tetap berjalan
  watch.loop();

  // Membaca kedua tombol
  bacaTombol();

  // =================================
  // AUTO PINDAH KE ANIMASI
  // =================================

  if (
    modeTampilan == 0 &&
    millis() - lastWatchInteraction >= waktuAutoAnimasi
  ) {

    modeTampilan = 1;

    Serial.println("Auto Mode: Animasi");

  }

  // =================================
  // POPUP NOTIFIKASI
  // =================================

  if (adaPopUp && millis() - waktuPopUp > 6000) {

    adaPopUp = false;

  }

  // =================================
  // MODE ANIMASI
  // =================================

  if (modeTampilan == 1) {

    if (modeAnimasi == 0) {

      // Animasi RoboEyes
      roboEyes.update();

    }

    else if (modeAnimasi == 1) {

      // Animasi Tidur
      animasiTidur();

    }

  }

  // =================================
  // MODE SMARTWATCH
  // =================================

  else {

    display.clearDisplay();

    if (adaPopUp) {

      tampilPopUpNotif();

    }

    else {

      if (halaman == 0) {

        tampilHalamanJam();

      }

      else if (halaman == 1) {

        tampilHalamanNotif();

      }

    }

    display.display();

  }

}

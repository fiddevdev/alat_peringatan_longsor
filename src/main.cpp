#include <Wire.h>
#include <MPU6050.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

MPU6050 mpu;

// Inisialisasi LCD I2C: alamat 0x27, 16 kolom x 2 baris
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin sensor getar SW-420
const int sw420Pin = 2;
int sw420Value = 0;

// Pin buzzer
const int buzzerPin = 3; // sambungkan buzzer ke pin D3

void setup() {
  Wire.begin();
  Serial.begin(9600);

  // Inisialisasi MPU6050
  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("Gagal terhubung dengan MPU6050!");
    while (1);
  }

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Inisialisasi pin SW-420
  pinMode(sw420Pin, INPUT);

  // Inisialisasi buzzer
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // pastikan mati di awal

  lcd.setCursor(0, 0);
  lcd.print("Sensor siap...");
  delay(1000);
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Konversi accelerometer ke g
  float Ax = ax / 16384.0;
  float Ay = ay / 16384.0;
  float Az = az / 16384.0;

  // Hitung sudut kemiringan (ROLL = kanan-kiri)
  float roll = atan2(Ay, sqrt(Ax * Ax + Az * Az)) * 180.0 / PI;

  // Baca sensor SW-420
  sw420Value = digitalRead(sw420Pin);

  // Kontrol buzzer berdasarkan roll
  if (roll > 15 || roll < -15) {
    digitalWrite(buzzerPin, HIGH); // aktifkan buzzer
  } else {
    digitalWrite(buzzerPin, LOW);  // matikan buzzer
  }

  // Tampilkan roll di LCD
  lcd.setCursor(0, 0);
  lcd.print("Roll: ");
  lcd.print(roll, 1);
  lcd.print((char)223); // Simbol derajat
  lcd.print("     ");   // hapus sisa karakter

  // Tampilkan status getar
  lcd.setCursor(0, 1);
  lcd.print("Vibr: ");
  if (sw420Value == HIGH) {
    lcd.print("Terdeteksi ");
  } else {
    lcd.print("Tidak ada ");
  }

  delay(500);
}

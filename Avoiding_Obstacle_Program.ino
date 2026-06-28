#include <AFMotor_R4.h>

// Inisialisasi 4 motor (M1, M2, M3, M4)
AF_DCMotor motor1(2);  // Roda Kanan Depan
AF_DCMotor motor2(3);  // Roda Kiri Depan
AF_DCMotor motor3(1);  // Roda Kanan Belakang
AF_DCMotor motor4(4);  // Roda Kiri Belakang

// Konfigurasi Motor & Sensor
#define KECEPATAN 130
const int trigPin = A0;
const int echoPin = A1;

#define SOUND_SPEED 0.034

long duration;
float distance;

void setup() {
  // Set kecepatan semua motor
  motor1.setSpeed(KECEPATAN);
  motor2.setSpeed(KECEPATAN);
  motor3.setSpeed(KECEPATAN);
  motor4.setSpeed(KECEPATAN);

  // Set pin sensor ultrasonik
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Pastikan motor berhenti saat awal menyala
  motorStop();
}

void loop() {
  // --- PROSES MEMBACA JARAK SENSOR ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Menggunakan timeout 30000 mS agar tidak macet jika tidak ada objek
  duration = pulseIn(echoPin, HIGH, 30000); 
  distance = duration * SOUND_SPEED / 2;

  // --- LOGIKA PERGERAKAN MOBIL ---
  // Jika mendeteksi objek kurang dari 10 cm (dan bukan 0 cm akibat error timeout)
  if (distance > 0 && distance < 10) {
    motorStop();    // 1. Mobil berhenti
    delay(2000);    //    selama 2 detik
    motorMundur();
    delay(1000);
    motorStop();
    delay(500);
    motorKanan();   // 2. Belok kanan
    delay(450);    
    motorStop();    //    Berhenti sejenak sebelum lurus kembali
    delay(200);
  } 
  else {
    // 3. Jika tidak ada objek < 10cm, mobil terus bergerak lurus maju
    motorMaju();
  }
  
  delay(50); // Delay singkat untuk stabilitas pembacaan sensor
}

// =====================
// Fungsi Gerakan Motor
// =====================

void motorMaju() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void motorMundur() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void motorKanan() {
  motor1.run(BACKWARD);  // Kanan Depan
  motor2.run(FORWARD);   // Kiri Depan
  motor3.run(BACKWARD);  // Kanan Belakang
  motor4.run(FORWARD);   // Kiri Belakang
}

void motorKiri() {
  motor1.run(FORWARD);   // Kanan Depan
  motor2.run(BACKWARD);  // Kiri Depan
  motor3.run(FORWARD);   // Kanan Belakang
  motor4.run(BACKWARD);  // Kiri Belakang
}

void motorStop() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
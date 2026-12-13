#include <Servo.h>

const int TRIG_PIN  = 4;
const int ECHO_PIN  = 3;
const int SERVO_PIN = 2;

const int JARAK_BUKA   = 10;   // cm, tutup terbuka jika objek lebih dekat dari ini
const int SUDUT_TUTUP  = 0;    // derajat, posisi tutup tertutup
const int SUDUT_BUKA   = 120;   // derajat, posisi tutup terbuka
const int WAKTU_BUKA   = 3000; // ms, lama tutup tetap terbuka

Servo servo;
bool terbuka = false;

long bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long durasi = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30 ms
  if (durasi == 0) return 999;                  // tidak ada pantulan
  return durasi * 0.034 / 2;                    // konversi ke cm
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servo.attach(SERVO_PIN);
  servo.write(SUDUT_TUTUP);
}

void loop() {
  long jarak = bacaJarak();
  Serial.print("Jarak: ");
  Serial.print(jarak);
  Serial.println(" cm");

  if (jarak > 0 && jarak < JARAK_BUKA && !terbuka) {
    servo.write(SUDUT_BUKA);
    terbuka = true;
    delay(WAKTU_BUKA);

    // Tunggu sampai tangan/objek menjauh sebelum menutup
    while (bacaJarak() < JARAK_BUKA) {
      delay(200);
    }

    servo.write(SUDUT_TUTUP);
    terbuka = false;
    delay(500);
  }

  delay(100);
}
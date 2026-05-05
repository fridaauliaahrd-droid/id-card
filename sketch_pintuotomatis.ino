#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

#define BUZZER 5
#define LED_HIJAU 6
#define LED_MERAH 7
#define SERVO_PIN 8

Servo myServo;
MFRC522 rfid(SS_PIN, RST_PIN);

// UID kartu yang diizinkan
byte kartuBenar[4] = {0x6B, 0x01, 0x03, 0x07};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(BUZZER, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);

  Serial.println("Tempelkan kartu RFID...");
}

void loop() {

  // Cek kartu baru
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID Kartu: ");

  // Tampilkan UID ke Serial Monitor
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  bool kartuCocok = true;

  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != kartuBenar[i]) {
      kartuCocok = false;
    }
  }

  // Jika kartu benar
  if (kartuCocok) {

    Serial.println("Akses diterima");

    digitalWrite(LED_HIJAU, HIGH);

    tone(BUZZER, 1200);
    delay(200);
    noTone(BUZZER);

    myServo.attach(SERVO_PIN);

    myServo.write(0);   // buka pintu
    delay(3000);

    myServo.write(90);  // tutup pintu
    delay(500);

    myServo.detach();

    digitalWrite(LED_HIJAU, LOW);
  }

  // Jika kartu salah
  else {

    Serial.println("Akses ditolak");

    digitalWrite(LED_MERAH, HIGH);

    for (int i = 0; i < 3; i++) {
      tone(BUZZER, 400);
      delay(300);
      noTone(BUZZER);
      delay(200);
    }

    digitalWrite(LED_MERAH, LOW);
  }

  rfid.PICC_HaltA();
}

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ---------------- Pin mapping ----------------
#define VIB_SENSOR  D2     // GPIO4 - vibration sensor OUT
#define IR_SENSOR   D3     // GPIO0 - IR sensor OUT
#define RELAY_PIN   D4     // GPIO2 - relay IN (solenoid lock)
#define BUZZER_PIN  D1     // GPIO5 - active buzzer (and DS18B20 data pin)
#define SERVO_PIN   D0     // GPIO16 - servo signal

// RFID connections
#define SS_PIN      D8     // SDA
#define RST_PIN     9      // SD2 (GPIO9)

// Temperature Sensor (DS18B20) on D1
#define TEMP_PIN    D1     // GPIO5 shared for temperature

MFRC522 mfrc522(SS_PIN, RST_PIN);  // RFID instance
Servo sprayServo;

// DS18B20 setup
OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

bool systemArmed = true;  // sensors active by default

// Store your tag UIDs here
byte authorizedUID[4] = {0x41, 0x65, 0x97, 0x04};  // Blue tag
byte unauthorizedUID[4] = {0xEC, 0x3E, 0x6C, 0x05}; // White tag

// Compare scanned card with stored UID
bool isSameUID(byte *uid, byte *storedUID) {
  for (byte i = 0; i < 4; i++) {
    if (uid[i] != storedUID[i]) return false;
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(VIB_SENSOR, INPUT);
  pinMode(IR_SENSOR, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  sprayServo.attach(SERVO_PIN);
  sprayServo.write(0);

  sensors.begin();   // Initialize DS18B20

  Serial.println(" System Ready — Monitoring IR, Vibration, RFID & Temperature");
}

void triggerAction() {
  Serial.println("⚠ ALERT! Triggering Lock + Buzzer + Spray");

  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  sprayServo.write(90);

  delay(5000);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);
  sprayServo.write(0);

  Serial.println(" System Reset — Monitoring again...\n");
}

void checkRFID() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) return;

  Serial.print("Card UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  // Compare UIDs
  if (isSameUID(mfrc522.uid.uidByte, authorizedUID)) {
    Serial.println(" Authorized access — System disarmed for 10 seconds");
    systemArmed = false;
    digitalWrite(BUZZER_PIN, LOW);
    delay(10000);  // 10-second maintenance window
    systemArmed = true;
    Serial.println(" System re-armed");
  } 
  else {
    Serial.println(" Unauthorized card detected! Triggering alarm...");
    triggerAction();
  }

  mfrc522.PICC_HaltA();
}

void checkTemperature() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println(" DS18B20 not detected!");
  } else {
    Serial.print(" Temperature: ");
    Serial.print(tempC);
    Serial.println(" °C");
  }
}

void loop() {
  checkRFID();  // Always check for card
  checkTemperature(); // Print temperature to Serial Monitor

  if (systemArmed) {
    int vib = digitalRead(VIB_SENSOR);
    int ir  = digitalRead(IR_SENSOR);

    if (vib == HIGH || ir == LOW) {
      delay(50);
      if (digitalRead(VIB_SENSOR) == HIGH || digitalRead(IR_SENSOR) == LOW) {
        Serial.println(" Sensor Triggered (IR or Vibration)!");
        triggerAction();
        delay(2000);
      }
    }
  }
}

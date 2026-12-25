/*
 * Arduino Motor Protection System
 * Author: Sumant Kumar (https://github.com/sumant-kumar-eee)
 * License: MIT
 *
 * Protects a single-phase motor / water pump against:
 * - Overload (current above set limit)
 * - Underload / dry run (current below set limit, pump running dry)
 * - Over-temperature (LM35 sensor on motor body)
 * On fault, the relay trips the motor, buzzer sounds, and the
 * fault is shown on the LCD. Manual reset via push button.
 *
 * Hardware:
 * - Arduino Uno
 * - ACS712 current sensor (30A) on A0, in series with motor
 * - LM35 temperature sensor on A1, fixed to motor body
 * - Relay module on D7 (drives contactor / motor supply)
 * - Buzzer on D8, reset push button on D6
 * - 16x2 LCD (RS=12, E=11, D4=5, D5=4, D6=3, D7=2)
 *
 * WARNING: Mains voltage is dangerous. Use proper isolation,
 * a suitably rated contactor, and qualified supervision.
 */

#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int CURRENT_PIN = A0;
const int TEMP_PIN = A1;
const int RELAY_PIN = 7;
const int BUZZER_PIN = 8;
const int RESET_PIN = 6;

// Settings - adjust to motor nameplate
const float OVERLOAD_AMPS = 8.0;    // trip above this current
const float UNDERLOAD_AMPS = 1.5;   // dry-run trip below this
const float MAX_TEMP_C = 80.0;      // trip above this temperature
const unsigned long START_DELAY_MS = 5000;  // ignore starting current
const unsigned long FAULT_DELAY_MS = 3000;  // fault must persist

bool tripped = false;
unsigned long startTime = 0;
unsigned long faultSince = 0;

float readCurrentRMS() {
  long sumSquares = 0;
  int samples = 0;
  unsigned long start = millis();
  while (millis() - start < 200) {
    float v = analogRead(CURRENT_PIN) * 5.0 / 1023.0;
    float i = (v - 2.5) / 0.066;  // ACS712-30A: 66 mV/A
    sumSquares += (long)(i * i * 1000);
    samples++;
  }
  return sqrt((float)sumSquares / samples / 1000.0);
}

float readTemperatureC() {
  int raw = analogRead(TEMP_PIN);
  return raw * 5.0 / 1023.0 * 100.0;  // LM35: 10 mV per degree C
}

void tripMotor(const char* reason) {
  tripped = true;
  digitalWrite(RELAY_PIN, LOW);   // disconnect motor
  digitalWrite(BUZZER_PIN, HIGH);
  lcd.clear();
  lcd.print("MOTOR TRIPPED");
  lcd.setCursor(0, 1);
  lcd.print(reason);
  Serial.print("Trip: ");
  Serial.println(reason);
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RESET_PIN, INPUT_PULLUP);
  lcd.begin(16, 2);
  Serial.begin(9600);
  digitalWrite(RELAY_PIN, HIGH);  // motor ON
  startTime = millis();
  lcd.print("Motor Protection");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1000);
}

void loop() {
  if (tripped) {
    if (digitalRead(RESET_PIN) == LOW) {  // manual reset
      tripped = false;
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(RELAY_PIN, HIGH);
      startTime = millis();
      faultSince = 0;
      lcd.clear();
      lcd.print("Reset - Running");
      delay(1000);
    }
    return;
  }

  float current = readCurrentRMS();
  float temp = readTemperatureC();
  bool starting = (millis() - startTime) < START_DELAY_MS;

  lcd.setCursor(0, 0);
  lcd.print(current, 1);
  lcd.print("A  ");
  lcd.print(temp, 0);
  lcd.print("C    ");
  lcd.setCursor(0, 1);
  lcd.print(starting ? "Starting...     " : "Motor Running   ");

  const char* fault = nullptr;
  if (!starting && current > OVERLOAD_AMPS) fault = "Overload";
  else if (!starting && current < UNDERLOAD_AMPS) fault = "Dry Run";
  else if (temp > MAX_TEMP_C) fault = "Over Temperature";

  if (fault) {
    if (faultSince == 0) faultSince = millis();
    if (millis() - faultSince > FAULT_DELAY_MS) tripMotor(fault);
  } else {
    faultSince = 0;
  }
  delay(200);
}

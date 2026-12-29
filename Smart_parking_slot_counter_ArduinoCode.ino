// Smart Parking System - 2 IR sensors, servo gate, 16x2 I2C LCD
// Change these pins if your wires are on different pins
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gate;

const int IR1 = 2;          // sensor before the gate (entry)
const int IR2 = 3;          // sensor after the gate (exit)
const int SERVO_PIN = 4;    // your own earlier code used 5, change if needed
const int TOTAL = 4;
const int CLOSED_ANGLE = 90;     // swapped to match your gate
const int OPEN_ANGLE = 0;

int slots = TOTAL;
bool gateOpen = false;

bool seen(int pin) { return digitalRead(pin) == LOW; }

// line for the web page: P,free,s1,s2,gate,event
void report(char event) {
  Serial.print("P,");
  Serial.print(slots);      Serial.print(',');
  Serial.print(seen(IR1));  Serial.print(',');
  Serial.print(seen(IR2));  Serial.print(',');
  Serial.print(gateOpen);   Serial.print(',');
  Serial.println(event);
}

void showHome() {
  lcd.clear();
  lcd.setCursor(4, 0); lcd.print("WELCOME!");
  lcd.setCursor(1, 1); lcd.print("Slot Left: ");
  lcd.print(slots);
}

void setGate(bool open) {
  gateOpen = open;
  gate.write(open ? OPEN_ANGLE : CLOSED_ANGLE);
}

// let one car through: wait for the other sensor, then close
void pass(int otherPin, char event) {
  setGate(true);
  showHome();
  report(event);
  unsigned long start = millis();
  while (!seen(otherPin) && millis() - start < 8000) delay(20);
  while (seen(otherPin)) delay(20);
  delay(1000);
  setGate(false);
  report('-');
}

void setup() {
  Serial.begin(9600);
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  gate.attach(SERVO_PIN);
  setGate(false);
  lcd.begin();
  lcd.backlight();
  lcd.setCursor(4, 0); lcd.print("ARDUINO");
  lcd.setCursor(1, 1); lcd.print("PARKING SYSTEM");
  delay(2000);
  showHome();
}

void loop() {
  if (Serial.available() && Serial.read() == 'R') {
    slots = TOTAL;
    showHome();
  }

  if (seen(IR1)) {
    if (slots > 0) {
      slots--;
      pass(IR2, 'E');
    } else {
      lcd.clear();
      lcd.setCursor(4, 0); lcd.print("SORRY :(");
      lcd.setCursor(2, 1); lcd.print("Parking Full");
      report('F');
      delay(2000);
      while (seen(IR1)) delay(20);
      showHome();
    }
  } else if (seen(IR2) && slots < TOTAL) {
    slots++;
    pass(IR1, 'X');
  }

  static unsigned long last = 0;
  if (millis() - last > 500) {
    last = millis();
    report('-');
  }
}

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

// Ultrasonic Pins
const int trigPin = 7;
const int echoPin = 8;

// LEDs
const int redLED = A0;
const int greenLED = A2;

// Buzzer
const int buzzer = 2;

long duration;
float distance;

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600);
}

void loop() {

  // Trigger Pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Read Echo
  duration = pulseIn(echoPin, HIGH, 30000);

  // No signal
  if(duration == 0) {

    lcd.setCursor(0,0);
    lcd.print("Scanning Obj  ");

    lcd.setCursor(0,1);
    lcd.print("....          ");

    noTone(buzzer);

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, LOW);

    delay(200);
    return;
  }

  // Distance
  distance = duration * 0.0343 / 2;

  // Ignore wrong values
  if(distance < 2 || distance > 400) {
    return;
  }

  Serial.println(distance);

  // ===== FIRST LINE =====

  lcd.setCursor(0,0);
  lcd.print("D:");
  lcd.print(distance);
  lcd.print("cm ");

  // SAFE
  if(distance > 7) {

    lcd.print("GO ");

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    noTone(buzzer);
  }

  // WARNING
  else if(distance > 5 && distance <= 7) {

    lcd.print("SLOW");

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    tone(buzzer, 1000);

    delay(120);

    noTone(buzzer);

    delay(180);
  }

  // DANGER
  else {

    lcd.print("STOP");

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    tone(buzzer, 2500);
  }

  // ===== SECOND LINE =====

  lcd.setCursor(0,1);

  // Smaller live bar
  int bars = map(distance, 2, 20, 10, 0);

  bars = constrain(bars, 0, 10);

  for(int i = 0; i < bars; i++) {
    lcd.print("|");
  }

  for(int i = bars; i < 10; i++) {
    lcd.print(" ");
  }

  lcd.print(" OBJ");

  delay(100);
}

//  Ayush Shaw - date 19/5/2026
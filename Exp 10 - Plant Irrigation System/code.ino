/* 
 * Application Purpose: Automated Plant Watering System
 * Author: Demilson Moreira Bose Junior, Leonardo Pereira Barros de Camargo, Pedro Didoné de Vasconcelos
 * 23S Internet of Things - Arduino - 207 COMP1045-23S-31962
 * Date: 11/07/2023
 * Time: 4:00 pm
 */

#include <LiquidCrystal.h>

// Declaring pin variables
const int BuzzerPin = 10;
const int LedRed = 12;
const int LedGreen = 11;
const int SoilMoistureSensor = A0;
const int WaterPump = 13;

// Initialize LCD (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

void setup() {
  pinMode(WaterPump, OUTPUT);
  pinMode(LedRed, OUTPUT);
  pinMode(LedGreen, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);

  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.clear();

  // Startup message animation
  String message1 = "Automated Plant";
  String message2 = "Watering System";

  lcd.setCursor(0, 0);
  for (int i = 0; i < message1.length(); i++) {
    lcd.print(message1.charAt(i));
    delay(100);
  }

  lcd.setCursor(0, 1);
  for (int i = 0; i < message2.length(); i++) {
    lcd.print(message2.charAt(i));
    delay(100);
  }

  delay(2500);
  lcd.clear();

  // Static labels
  lcd.setCursor(0, 0);
  lcd.print("Moisture =");
  lcd.setCursor(0, 1);
  lcd.print("Water Pump =");
}

void loop() {
  int sensorValue = analogRead(SoilMoistureSensor);
  int mappedValue = constrain(map(sensorValue, 0, 876, 0, 99), 0, 99);

  // Print moisture percentage cleanly
  lcd.setCursor(11, 0);
  if (mappedValue < 10) {
    lcd.print(" "); // Clear leftover tens digit
  }
  lcd.print(mappedValue);
  lcd.print("%");

  // Control pump, LEDs, and buzzer
  lcd.setCursor(13, 1);
  if (mappedValue < 50) {
    digitalWrite(WaterPump, HIGH);
    digitalWrite(LedGreen, HIGH);
    digitalWrite(LedRed, LOW);
    lcd.print("ON ");
    playSound();
  } else {
    digitalWrite(WaterPump, LOW);
    digitalWrite(LedGreen, LOW);
    digitalWrite(LedRed, HIGH);
    lcd.print("OFF");
  }
}

void playSound() {
  tone(BuzzerPin, 87, 100);
  delay(1000);
}

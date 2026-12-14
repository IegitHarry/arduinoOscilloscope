// C++ code
//
#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);

unsigned long startMillis = millis();

void setup() {
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  
  lcd.begin(16, 2);
  lcd.setBacklight(1);
}

void loop() {
  int motorSpeed = map(analogRead(A0), 0, 1023, -100, 100);
  long estimatedRPM = map(motorSpeed, -100, 100, -50, 50);

  if (abs(estimatedRPM) <= 2) {
    estimatedRPM = 0;
    motorSpeed = 0;
  }
  
  int pwmValue = map(abs(motorSpeed), 0, 100, 0, 255);
  
  if (motorSpeed > 0) {
    digitalWrite(8, HIGH);
    digitalWrite(7, LOW);
    analogWrite(9, pwmValue);
  }
  else if (motorSpeed < 0) {
    digitalWrite(8, LOW);
    digitalWrite(7, HIGH);
    analogWrite(9, pwmValue);
  }
  else {
    digitalWrite(8, LOW);
    digitalWrite(7, LOW);
    digitalWrite(9, HIGH);
  }
	
  if(millis() - startMillis > 200) {
    lcd.setCursor(0, 0);
  	lcd.print(estimatedRPM);
    lcd.print(" RPM             ");
    startMillis = millis();
  }
}

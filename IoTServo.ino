#include <Servo.h>

Servo myServo;

const int servoPin = 9;
const int redLed = 7;

String entered = "";
String correctPass = "9573";

void setup() {
  Serial.begin(9600);

  myServo.attach(servoPin);
  pinMode(redLed, OUTPUT);

  myServo.write(0);
  Serial.println("Enter 4-digit password:");
}

void loop() {

  if (Serial.available() > 0) {
    char c = Serial.read();

    if (isDigit(c)) {
      entered += c;
      Serial.print(c);
    }

    if (entered.length() == 4) {
      Serial.println();

      if (entered == correctPass) {
        Serial.println("Correct password! Unlocking door...");
        digitalWrite(redLed, LOW); 
        myServo.write(90); 
        delay(3000);
        myServo.write(0);
        Serial.println("Door locked.");
      } 
      else {
        Serial.println("Incorrect password!");
        digitalWrite(redLed, HIGH);
        delay(2000);
        digitalWrite(redLed, LOW);
      }

      entered = "";
      Serial.println("Enter password again:");
    }
  }
}

#include <LiquidCrystal.h>

LiquidCrystal lcd(36, 37, 26, 27, 28, 29);

int aPin = 22;
int bPin = 23;
int cPin = 24;
int dPin = 25;
int ePin = 26;
int fPin = 27;
int gPin = 28;
int dpPin = 33;

int GND1 = 34;
int GND2 = 35;
int GND3 = 38;
int GND4 = 39;

int dig1 = 0;
int dig2 = 0;
int dig3 = 0;
int dig4 = 0;

unsigned long previousMillis = 0;
const long interval = 1000;

byte numbers[10][7] = {

  {1,1,1,1,1,1,0}, //0
  {0,1,1,0,0,0,0}, //1
  {1,1,0,1,1,0,1}, //2
  {1,1,1,1,0,0,1}, //3
  {0,1,1,0,0,1,1}, //4
  {1,0,1,1,0,1,1}, //5
  {1,0,1,1,1,1,1}, //6
  {1,1,1,0,0,0,0}, //7
  {1,1,1,1,1,1,1}, //8
  {1,1,1,1,0,1,1}  //9
};

void setup() {

  lcd.begin(16, 2);
  lcd.print("Counter:");

  pinMode(aPin, OUTPUT);
  pinMode(bPin, OUTPUT);
  pinMode(cPin, OUTPUT);
  pinMode(dPin, OUTPUT);
  pinMode(ePin, OUTPUT);
  pinMode(fPin, OUTPUT);
  pinMode(gPin, OUTPUT);
  pinMode(dpPin, OUTPUT);

  pinMode(GND1, OUTPUT);
  pinMode(GND2, OUTPUT);
  pinMode(GND3, OUTPUT);
  pinMode(GND4, OUTPUT);

  digitalWrite(GND1, LOW);
  digitalWrite(GND2, LOW);
  digitalWrite(GND3, LOW);
  digitalWrite(GND4, LOW);
}

void loop() {

  refreshDisplay();

  unsigned long currentMillis = millis();

  if(currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    incrementCounter();

    updateLCD();
  }
}

void displayDigit(int number) {

  digitalWrite(aPin, numbers[number][0]);
  digitalWrite(bPin, numbers[number][1]);
  digitalWrite(cPin, numbers[number][2]);
  digitalWrite(dPin, numbers[number][3]);
  digitalWrite(ePin, numbers[number][4]);
  digitalWrite(fPin, numbers[number][5]);
  digitalWrite(gPin, numbers[number][6]);
}

void refreshDisplay() {

  digitalWrite(GND1, HIGH);
  displayDigit(dig1);
  delay(4);
  digitalWrite(GND1, LOW);

  digitalWrite(GND2, HIGH);
  displayDigit(dig2);
  delay(4);
  digitalWrite(GND2, LOW);

  digitalWrite(GND3, HIGH);
  displayDigit(dig3);
  delay(4);
  digitalWrite(GND3, LOW);

  digitalWrite(GND4, HIGH);
  displayDigit(dig4);
  delay(4);
  digitalWrite(GND4, LOW);
}

void incrementCounter() {

  dig1++;

  if(dig1 > 9) {
    dig1 = 0;
    dig2++;
  }

  if(dig2 > 9) {
    dig2 = 0;
    dig3++;
  }

  if(dig3 > 9) {
    dig3 = 0;
    dig4++;
  }

  if(dig4 > 9) {
    dig4 = 0;
  }
}

void updateLCD() {

  lcd.setCursor(0,1);

  lcd.print(dig4);
  lcd.print(dig3);
  lcd.print(dig2);
  lcd.print(dig1);
  lcd.print("   ");
}
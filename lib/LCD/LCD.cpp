#include <librobus.h>
#include <LiquidCrystal.h>

// Broches utilisés pour les fonctions du LCD
// Broche 1 = GND / 2 = 5V / 3(VE) = GND / 4(RW) = GND
const int PIN_RS = 38;
const int PIN_E  = 39;
const int PIN_D4 = 40;
const int PIN_D5 = 41;
const int PIN_D6 = 42;
const int PIN_D7 = 43;
// const int PIN_RS = 6;
// const int PIN_E  = 7;
// const int PIN_D4 = 5;
// const int PIN_D5 = 4;
// const int PIN_D6 = 3;
// const int PIN_D7 = 2;

LiquidCrystal lcd(PIN_RS, PIN_E, PIN_D4, PIN_D5, PIN_D6, PIN_D7);


// 180°-rotated 'F'
uint8_t flipF[8] = {
  0b00001,
  0b00001,
  0b00001,
  0b01111,
  0b00001,
  0b00001,
  0b11111,
  0b00000
};

// 180°-rotated 'U'
uint8_t flipU[8] = {
  0b01110,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b10001,
  0b00000
};

// 180°-rotated '?'
uint8_t flipQ[8] = {
  0b00100,
  0b00000,
  0b00100,
  0b01000,
  0b10000,
  0b10001,
  0b01110,
  0b00000
};

void startLCD() {
  delay(100);
  lcd.begin(16, 4); // Use (16, 4) if your screen has 16 columns

lcd.createChar(1, flipF); // \x01 = upside-down F
  lcd.createChar(2, flipU); // \x02 = upside-down U
  lcd.createChar(3, flipQ); // \x03 = upside-down ?

  lcd.clear(); // Returns the LCD from CGRAM to normal display mode
  delay(5);
}

void LCD(const char* ligne1,const char* ligne2,const char* ligne3,const char* ligne4) {
  lcd.clear();
  delay(5);
  lcd.setCursor(0, 0);
  lcd.write(ligne1);
  delay(5);
  lcd.setCursor(0, 1);
  lcd.write(ligne2);
  delay(5);
  lcd.setCursor(0, 2);
  lcd.write(ligne3);
  delay(5);
  lcd.setCursor(0, 3);
  lcd.write(ligne4);
}

void clearLCD(){
  lcd.clear();
}
/* LCD("Allo","",)
void loop() {
  LCD("Entrez votre age","dans le clavier","numerique","Oui: 1    Non: 2");

  delay (1000);

  LCD("MERCI !","","","");

  delay(1000);
}
*/
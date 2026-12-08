#include <Keypad.h>
#include <Arduino.h>

const byte ROWS = 4; 
const byte COLS = 4; 

char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3', 'F'},
  {'4', '5', '6', 'E'},
  {'7', '8', '9', 'D'},
  {'A', '0', 'B', 'C'}
};

byte rowPins[ROWS] = {47, 46, 45, 44};  
byte colPins[COLS] = {29, 37, 49, 48};  //Félix et Santiago sont tlm perdu c fou
// byte rowPins[ROWS] = {30, 32, 34, 36};  
// byte colPins[COLS] = {22, 24, 26, 28}; 

Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS); 

char getNumpad() {
  return customKeypad.getKey();
}


#include "Tastatur.h"

Tastatur Tastatur_1 (
1,    // Microcontroller (1 = Uno)
17,  // Number of connected pins

// Keypad matrix pins
A5, A4, A3, A2,
A1, A0, 12,  7,
 6,  5,  4,  3,
 2, 10, 11,  9,
 8
);

byte Taster = 0;

byte lastTaster = 0;

void setup() {

  Serial.begin(9600);

}

void loop() {

  // Read keypad matrix
  Tastatur_1.Tasterloop();
  
  // Read last pressed button
  Taster = Tastatur_1.Tasteausgeben();

  // Print only on state change
  if (Taster != lastTaster) {

    // Print numbers directly
    if(Taster <=10){
      Serial.println(Taster);
    }

    else{

      // Special characters are returned as ASCII values
      // and must be converted to char for serial output
      Serial.println((char)Taster);
    }

    lastTaster = Taster;
  }
}


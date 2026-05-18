# ⌨️ Arduino-Tastatur-Library

A high-performance Arduino library for controlling a 5x4 keypad matrix with:
- direct AVR port access
- software debouncing
- finite state machine (State Machine)
- ASCII translation of key values

The library was optimized for fast scan cycles  
(~30.5 ms per cycle).

## ✨ Features
- ⚡ Direct register access (`PINB`, `PINC`, `PIND`)
- 🔧 Software debouncing
- 🧠 State machine for process control
- 🔤 Translation of key presses into ASCII values
- 📟 Support for multiple AVR boards
- 🧩 Fully customizable keypad layout

## ✅ Supported Boards
- Arduino Uno
- Arduino Mega 2560

## 📦 Installation
1. Download or clone the repository

```bash
git clone https://github.com/Manufuisch/Tastatur-Arduino-Library.git
```

2. Copy the folder into the Arduino `libraries` directory  
3. Restart the Arduino IDE

## 🚀 Example

### Setup:
<img width="1948" height="1197" alt="image" src="https://github.com/user-attachments/assets/1a2e489a-de11-4b2f-ad8d-8c65697517e6" />

### Circuit Diagram:
<img width="1501" height="1163" alt="image" src="https://github.com/user-attachments/assets/5ae4fbbe-3421-4f26-9538-d0dfe81f70e1" />

```cpp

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

```

## 🔌 Key Assignment

Key initialization starts at the bottom right corner.

The pins are assigned:
1. from right to left
2. then one row upward

The red arrows in the image show the order of the constructor parameters.

<img width="593" height="790" alt="image" src="https://github.com/user-attachments/assets/62b927a2-4c65-43bf-a83e-02609ca0b91c" />

## 🔤 ASCII Mapping

| Key | ASCII |
| --- | --- |
|  +  | 43 |
|  -  | 45 |
|  *  | 42 |
|  /  | 47 |
|  =  | 61 |
|  ,  | 44 |

## 🧠 Functionality

The library uses direct AVR port access for fast keypad state detection.

The internal state machine performs the following steps:
1. Read ports
2. Debounce inputs
3. Check key states
4. Detect pressed key
5. Translate key value

## 📚 Documentation
Detailed API documentation will be added soon.

## 👨‍💻 Author
Emanuel Fischer

## 📄 License
MIT License

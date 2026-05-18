# ⌨️Arduino-Tastatur-Library

Eine performante Arduino-Bibliothek zur Ansteuerung einer 5x4 Tastenmatrix mit:
- direktem AVR-Portzugriff
- softwarebasierter Entprellung
- Zustandsautomat (State Machine)
- ASCII-Übersetzung der Tastenwerte
Die Bibliothek wurde für schnelle Scanzyklen optimiert
(~30,5 ms pro Zyklus).

## ✨ Features
- ⚡ Direkter Registerzugriff (PINB, PINC, PIND)
- 🔧 Software-Entprellung
- 🧠 Zustandsautomat zur Ablaufsteuerung
- 🔤 Übersetzung der Tasten in ASCII-Werte
- 📟 Unterstützung mehrerer AVR-Boards
- 🧩 Frei anpassbares Tastaturlayout

## ✅ Unterstützte Boards
- Arduino Uno
- Arduino Mega 2560

## 📦 Installation
1. Repository herunterladen oder klonen
````
(git clone https://github.com/Manufuisch/Tastatur-Arduino-Library.git)
````
3. Ordner in das Arduino-libraries Verzeichnis kopieren
4. Arduino IDE neu starten

## 🚀 Beispiel

```cpp

#include "Tastatur.h"

//                   Mikrocontroller: Nr.1 (Arduino UNO), Anzahl Angeschlossener Pins: 17, Taster werden pro X-Achse jeweils von rechts nach links initialisiert(start der ersten Reihe ganz unten);
Tastatur Tastatur_1 (
1,    // Mikrocontroller (1 = Uno)
17,  // Anzahl angeschlossener Pins
//Pins, welche an Taster angeschlossen sind.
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
//Taster Auslesen
  Tastatur_1.Tasterloop();

  Taster = Tastatur_1.Tasteausgeben();
  if (Taster != lastTaster) {
    if(Taster <=10){
      Serial.println(Taster);}
    else{
       // Zeichen werden als [ASCII-Code](Arduino_Tastatur/README.md) ausgegeben
      Serial.println((char)Taster);}
    lastTaster = Taster;
  }
}

````

## 🧠 Funktionsweise
Die Bibliothek verwendet direkten AVR-Portzugriff zur schnellen Erkennung von Tastenzuständen.
Der Ablauf erfolgt über eine interne Zustandsmaschine:
1. Ports auslesen
2. Entprellen
3. Tastenzustand prüfen
4. Gedrückte Taste erkennen
5. Taste übersetzen

🔤 ASCII-Zuordnung
| Taste | ASCII |
| --- | --- |
|  +  | 43 |
|  -	| 45 |
|  *	| 42 |
|  /	| 47 |
|  =	| 61 |
|  ,	| 44 |

##  📚 Dokumentation
Eine ausführliche API-Dokumentation folgt.

## 👨‍💻 Autor
Emanuel Fischer

## 📄 Lizenz
MIT License

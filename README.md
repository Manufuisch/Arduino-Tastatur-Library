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

### Aufbau:
<img width="1948" height="1197" alt="image" src="https://github.com/user-attachments/assets/1a2e489a-de11-4b2f-ad8d-8c65697517e6" />

### Schaltplan:
<img width="1501" height="1163" alt="image" src="https://github.com/user-attachments/assets/5ae4fbbe-3421-4f26-9538-d0dfe81f70e1" />


```cpp

#include "Tastatur.h"

Tastatur Tastatur_1 (
1,    // Mikrocontroller (1 = Uno)
17,  // Anzahl angeschlossener Pins
// Pins der Tastenmatrix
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
  // Tastermatrix auslesen
  Tastatur_1.Tasterloop();

  Taster = Tastatur_1.Tasteausgeben();
  // Nur bei Änderung ausgeben
  if (Taster != lastTaster) {
  // Zahlen direkt ausgeben
    if(Taster <=10){
      Serial.println(Taster);}
    else{
      //Die Sonderzeichen werden als ASCII-Werte zurückgegeben und müssen für die serielle Ausgabe in `char` umgewandelt werden.
      Serial.println((char)Taster);}
    lastTaster = Taster;
  }
}

````

## 🔌 Taster-Zuordnung

Die Initialisierung der Taster beginnt unten rechts.

Die Pins werden:
1. von rechts nach links eingetragen
2. anschließend eine Reihe nach oben gewechselt

Die roten Pfeile im Bild zeigen die Reihenfolge der Übergabeparameter.

<img width="593" height="790" alt="image" src="https://github.com/user-attachments/assets/62b927a2-4c65-43bf-a83e-02609ca0b91c" />

## 🔤 ASCII-Zuordnung
| Taste | ASCII |
| --- | --- |
|  +  | 43 |
|  -	| 45 |
|  *	| 42 |
|  /	| 47 |
|  =	| 61 |
|  ,	| 44 |

## 🧠 Funktionsweise
Die Bibliothek verwendet direkten AVR-Portzugriff zur schnellen Erkennung von Tastenzuständen.
Der Ablauf erfolgt über eine interne Zustandsmaschine:
1. Ports auslesen
2. Entprellen
3. Tastenzustand prüfen
4. Gedrückte Taste erkennen
5. Taste übersetzen

##  📚 Dokumentation
Eine ausführliche API-Dokumentation folgt.

## 👨‍💻 Autor
Emanuel Fischer

## 📄 Lizenz
MIT License

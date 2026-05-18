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
````bash (git clone https://github.com/Manufuisch/Tastatur-Arduino-Library.git) ````
3. Ordner in das Arduino-libraries Verzeichnis kopieren
4. Arduino IDE neu starten

## 🚀 Beispiel

```cpp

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

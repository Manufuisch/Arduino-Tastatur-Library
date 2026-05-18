
#ifndef Tastatur_h
#define Tastatur_h

#include <Arduino.h>
/*
------------------------------------------------------------
Tastatur Bibliothek
------------------------------------------------------------

Beschreibung:
Diese Klasse implementiert eine 5x4 Tastenmatrix
mit direktem AVR-Portzugriff und softwarebasierter
Entprellung.

Funktionen:
- Auslesen von Tastenmatrizen
- Software-Entprellung
- Zustandsautomat zur Ablaufsteuerung
- Übersetzung von Matrixpositionen in ASCII-Werte
- Unterstützung mehrerer Mikrocontroller

Autor: Emanuel Fischer
Version: 2.0
------------------------------------------------------------
------------------------------------------------------------
Klasse: Tastatur

Verantwortlich für:
- Initialisierung der Tastenmatrix
- Auslesen der Ports
- Entprellung
- Zustandssteuerung
- Übersetzung der Tasteneingaben

Die Klasse arbeitet mit direktem Registerzugriff
(PINB, PINC, PIND), um schnelle Scanzyklen (ca. 30,5 ms pro Zyklus)
zu ermöglichen.
*/
class Tastatur {
private:
  //Puffer für Taster Pins
  byte Wert[20];

  byte ERROR = 0b0;

  /*
  Führt softwarebasierte Entprellung durch.
  
  Ueberprueft ob Tasterzustand innerhalb des debounceDelay stabil
  geblieben ist, übernimmt gegebenfalls Tasterzustand für nachfolgende
  Funktionen.
  */
  void Entprellen(void);

  uint8_t lastButtonState[3]{ LOW, LOW, LOW };
  unsigned long lastDebounceTime[3];
  uint8_t buttonState[3];

  /*
  Ueberprueft ob ein Port LOW Signal enthält.
  
  Vergleicht Port Zustand welcher als Binaer Code angegeben ist,
  mit angegebener Ungedruecktmaske, weicht Port von Ungedrueckt-
  maske ab wird dieser Port nachfolgender Gedrueckt()
  Funktion übergeben. Falls keine abweichungen bestehen, wird Zustand 
  auf Ungedrueckt geandert (Schleife beginnt von neu).
  */
  void Tastenzustand_Pruefen(void);

  /*
  Ermittelt gedrueckten Pin.
  
  Vergleicht pro for-Schleife jeweils einen Bit des Port mit BitMaske,
  wird ein LOW-Bit erkannt, wird abhängig von
  aktiven Port zugehörige Pinnummer berechnet.
  */
  void Gedrueckt(void);
  byte PortGedrueckt;
  int PinGedrueckt;

  const byte B = 0;
  const byte C = 1;
  const byte D = 2;
  /*
  Übersetzt den gedrückten Pin in einen layoutabhängigen Zeichenwert.

  Ermittelt die Position des gedrückten Pins innerhalb der
  Pins_Matrix und verwendet die entsprechenden Koordinaten,
  um den zugehörigen Wert aus der Layout_1-Matrix auszulesen.
  */
  void Uebersetzen(void);

  //Enthält die ASCII-Codierung der nichtnumerischen
  //Tastenwerte des Tastaturlayouts.
  enum Uebersetzte_Zeichen : char {
    NotDefined = 63,
    Delete = 26,
    Addieren = 43,
    Subtrahieren = 45,
    Multiplizieren = 42,
    Dividieren = 47,
    Komma = 44,
    IstGleich = 61,
  };

  /*
  Solange kein erster Taster als gedrueckt
  registriert wurde ist Zustand NotDefined.
  */
  uint8_t UebersetzterWert = NotDefined;

  /*
  Matrix definiert Tastaturlayout.
  Matrix kann nach belieben geändert werden.
  */
  const uint8_t Layout_1[5][4]{
    // Reihe X_0   Reihe X_1   Reihe X_2       Reihe X_3
    { NotDefined, NotDefined, NotDefined,         Delete },  //Reihe Y_0
    { 7,                   8,          9, Multiplizieren },  //Reihe Y_1
    { 4,                   5,          6,   Subtrahieren },  //Reihe Y_2
    { 1,                   2,          3,       Addieren },  //Reihe Y_3
    { Dividieren,          0,      Komma,      IstGleich }   //Reihe Y_4
  };

  uint8_t Pins_Matrix[5][4];

  //Zustände in der sich Zustandsmaschine befinden kann.
  enum class Zustand {
    Tastenauslesen,
    Ungedrueckt,
    Entprellen,
    Tastenzustand_Pruefen,
    Gedrueckt,
    Uebersetzen,
  };

  //Startzustand ist Tastenauslesen
  Zustand aktuellerZustand = Zustand::Tastenauslesen;

  /*
  Zustandsmaschine zur Steuerung der Programmablaeufe. 
 
  Die Zustandsmaschine verarbeitet pro Durchlauf genau
  einen definierten Zustand und regelt die Uebergaenge
  zwischen den Zustaenden.
  */
  void StateMachine(void);

  uint8_t BitMaske_PortB = 0;
  uint8_t BitMaske_PortC = 0;
  uint8_t BitMaske_PortD = 0;

  //Speichert den entprellten Zustand der eingelesenen Ports,
  //da sonst weitere 3 Variablen für jeden Port erstellt werden müssten.
  uint8_t PortEntprell_Array[3];

  uint8_t PortB = 0;
  uint8_t PortC = 0;
  uint8_t PortD = 0;

  const byte MaxAnzahlXAchse = 3;

  const byte MaxAnzahlYAchse = 4;

public:
  /*
  Initialisiert Taster-Pins, erstellt Bitmasken für Ports und baut die Matrix auf.

  Erfasst die Taster-Pins und speichert diese im Puffer-Array 'Wert[]'.
  Erstellt eine Bitmaske, in der je nach ausgewähltem Mikrocontroller und angegebener
  Taster-Anzahl alle unbenutzten Pins eines Ports HIGH gesetzt werden. Dadurch
  werden diese automatisch stummgeschaltet und müssen in der Auswertung
  der ausgelesenen Port-Bitmaske nicht mitberücksichtigt werden. Erstellt
  aus den angegebenen Pins eine 5x4-Array-Matrix (erster angegebener Pin
  unten rechts, letzter Pin oben links). Da für die Matrix 17 physische Pins
  übergeben werden, werden die restlichen 3 Plätze als 'NotDefined' deklariert.
  */
  Tastatur(byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte, byte);
  /*
  Ermöglicht Nutzer Zugriff auf ERROR Variable,
  zur vereinfachung der Fehlersuche.
  */
  byte ERROR_CODE(void) {
    return ERROR;
  };

  void Tasterloop(void) {
    StateMachine();
  };
  byte Tasteausgeben(void) {
    return UebersetzterWert;
  }
};

#endif

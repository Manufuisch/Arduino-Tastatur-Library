````
#include "Arduino.h"
#include "Tastatur.h"


Tastatur::Tastatur(byte Mikrocontroller, byte PINSAngeschlossen, byte a, byte b, byte c, byte d, byte e, byte f, byte g, byte h, byte i, byte j, byte k, byte l, byte m, byte n, byte o, byte p, byte q) {

  const byte AnzahlMaxAnschliessbarePins = 17;

  const byte Arduino_UnoPinMenge = 20;
  const byte Arduino_Mega2560PinMenge = 60;
  const byte ESP32_Wroom32PinMenge = 28;
  const byte ESP32_S3PinMenge = 45;

  const uint8_t MAX_PINS_Mikrocontroller = 60;
  const uint8_t MAX_NichtAngeschlossenePins = 45;

  byte Mikrocontroller_PINS = 0;

  byte Zaehler_Tasten = 0;

  // Zuweisung der Pin-Limits basierend auf dem gewählten Mikrocontroller
  switch (Mikrocontroller) {
    case 1:  //Arduino UNO /ATMega328P /ATMega8
      Mikrocontroller_PINS = Arduino_UnoPinMenge;
      break;
    case 2:  //Arduino Mega 2560
      Mikrocontroller_PINS = Arduino_Mega2560PinMenge;
      break;
    case 3:  //ESP32-Wroom-32
      Mikrocontroller_PINS = ESP32_Wroom32PinMenge;
      break;
    case 4:  //ESP32-S3
      Mikrocontroller_PINS = ESP32_S3PinMenge;
      break;
  }


  Wert[0] = a;
  Wert[1] = b;
  Wert[2] = c;
  Wert[3] = d;
  Wert[4] = e;
  Wert[5] = f;
  Wert[6] = g;
  Wert[7] = h;
  Wert[8] = i;
  Wert[9] = j;
  Wert[10] = k;
  Wert[11] = l;
  Wert[12] = m;
  Wert[13] = n;
  Wert[14] = o;
  Wert[15] = p;
  Wert[16] = q;
  Wert[17] = NotDefined;
  Wert[18] = NotDefined;
  Wert[19] = NotDefined;

  for (int i = 0; i < PINSAngeschlossen && Wert[i] <= Mikrocontroller_PINS && Wert[i] >= 0; i++) {
    pinMode(Wert[i], INPUT_PULLUP);
    Zaehler_Tasten++;
  }

  if (Zaehler_Tasten == PINSAngeschlossen) {  // Status: Erfolgreich initialisiert
    ERROR = 0b1;
  }

  else {
    ERROR = 0b10;  // Fehler: Ungültige Pin-Nummer übergeben
  }

  //BitMasken Erstellung
  byte PINS_Mikrocontroller = 0;
  byte AngeschlossenePINS = 0;

  if (PINSAngeschlossen >= 0 && PINSAngeschlossen <= AnzahlMaxAnschliessbarePins) {
    AngeschlossenePINS = PINSAngeschlossen;
  } else {
    ERROR = 0b11;  //Fehler: Ungültige Anzahl an Angeschlossenen Pins
  }
  if (Mikrocontroller_PINS >= 0) {
    PINS_Mikrocontroller = Mikrocontroller_PINS;
  } else {
    ERROR = 0b100;  //Fehler: Ungültige Anzahl an Mikrocontroller Pins
  }

  uint8_t OldBitMaske_PortB = 0;
  uint8_t OldBitMaske_PortD = 0;
  uint8_t OldBitMaske_PortC = 0;

  uint8_t BitMaske_Ports_Zwischenspeicher = 0;

  byte ZeahlerAngeschlossenenPins = 0;
  bool ZaehlerSindGleich = false;
  byte NichtAngeschlossenePins = PINS_Mikrocontroller - AngeschlossenePINS;

  byte UnbelegteArrayPlaetze_PortB = 0;
  byte UnbelegteArrayPlaetze_PortC = 0;
  byte UnbelegteArrayPlaetze_PortD = 0;

  uint8_t NichtAngeschlossenePins_PortB[MAX_NichtAngeschlossenePins];
  uint8_t NichtAngeschlossenePins_PortC[MAX_NichtAngeschlossenePins];
  uint8_t NichtAngeschlossenePins_PortD[MAX_NichtAngeschlossenePins];

  byte MaxPinsPortD = 7;
  byte MinPinsPortB = 8;
  byte MaxPinsPortB = 13;
  byte MinPinsPortC = 14;
  byte MaxPinsPortC = 20;

  byte AbzugZaehlenAbEins = 1;

  uint8_t MikrocontrollerPins[MAX_PINS_Mikrocontroller];

  for (int i = 0; i < PINS_Mikrocontroller; i++) {
    MikrocontrollerPins[i] = i;
  }

  for (int Zeahler_Array = 0; Zeahler_Array < PINS_Mikrocontroller; Zeahler_Array++) {

    for (int ZeahlerAngeschlossenenPins = 0; ZeahlerAngeschlossenenPins < AngeschlossenePINS; ZeahlerAngeschlossenenPins++) {

      if (MikrocontrollerPins[Zeahler_Array] == Wert[ZeahlerAngeschlossenenPins]) { ZaehlerSindGleich = true; }

      if (ZaehlerSindGleich == false && ZeahlerAngeschlossenenPins == AngeschlossenePINS - AbzugZaehlenAbEins) {

        if (MikrocontrollerPins[Zeahler_Array] <= MaxPinsPortD) {
          NichtAngeschlossenePins_PortD[UnbelegteArrayPlaetze_PortD] = MikrocontrollerPins[Zeahler_Array];
          UnbelegteArrayPlaetze_PortD++;
        }
        if (MikrocontrollerPins[Zeahler_Array] <= MaxPinsPortB && MikrocontrollerPins[Zeahler_Array] >= MinPinsPortB) {
          NichtAngeschlossenePins_PortB[UnbelegteArrayPlaetze_PortB] = MikrocontrollerPins[Zeahler_Array] - MinPinsPortB;
          UnbelegteArrayPlaetze_PortB++;
        }
        if (MikrocontrollerPins[Zeahler_Array] <= MaxPinsPortC && MikrocontrollerPins[Zeahler_Array] >= MinPinsPortC) {
          NichtAngeschlossenePins_PortC[UnbelegteArrayPlaetze_PortC] = MikrocontrollerPins[Zeahler_Array] - MinPinsPortC;
          UnbelegteArrayPlaetze_PortC++;
        }
      }
    }
    ZaehlerSindGleich = false;
  }

  const byte EinenBitWeiterVerschieben = 1;

  /*
  Erstellt die Bitmasken für die Ports B, C und D.
  Die Schleifen verschieben die Bits für die ungenutzten Pins an die entsprechende 
  Position und verknüpfen sie mittels ODER-Operation schrittweise zu einer Gesamtmaske.
  */
  for (int i = 0; i < UnbelegteArrayPlaetze_PortB; i++) {
    uint8_t BitMaske_Ports_Zwischenspeicher = EinenBitWeiterVerschieben << NichtAngeschlossenePins_PortB[i];
    BitMaske_PortB = BitMaske_Ports_Zwischenspeicher | OldBitMaske_PortB;
    OldBitMaske_PortB = BitMaske_PortB;
  }


  for (int i = 0; i < UnbelegteArrayPlaetze_PortD; i++) {
    uint8_t BitMaske_Ports_Zwischenspeicher = EinenBitWeiterVerschieben << NichtAngeschlossenePins_PortD[i];
    BitMaske_PortD = BitMaske_Ports_Zwischenspeicher | OldBitMaske_PortD;
    OldBitMaske_PortD = BitMaske_PortD;
  }


  for (int i = 0; i < UnbelegteArrayPlaetze_PortC; i++) {
    uint8_t BitMaske_Ports_Zwischenspeicher = EinenBitWeiterVerschieben << NichtAngeschlossenePins_PortC[i];
    BitMaske_PortC = BitMaske_Ports_Zwischenspeicher | OldBitMaske_PortC;
    OldBitMaske_PortC = BitMaske_PortC;
  }
  //5 x 4 Pins Matrix
  byte XAchse_Definieren = 23;
  byte X_Achse_Zaehler = 23;
  const byte Subtrahieren_Pins_XAchse = 4;

  for (int i = 0; i <= 3; i++) {
    XAchse_Definieren = X_Achse_Zaehler - i;
    for (int c = 0; c <= MaxAnzahlYAchse; c++) {
      XAchse_Definieren = XAchse_Definieren - Subtrahieren_Pins_XAchse;

      Pins_Matrix[c][i] = Wert[XAchse_Definieren];
    }
  }
}

void Tastatur::Uebersetzen(void) {

  uint8_t WertGesucht = PinGedrueckt;
  bool Gefunden = false;
  uint8_t AktuellerWertMatrix;
  for (int i = 0; true != Gefunden && i <= MaxAnzahlXAchse; i++) {
    for (int c = 0; true != Gefunden && c <= MaxAnzahlYAchse; c++) {
      AktuellerWertMatrix = Pins_Matrix[c][i];
      if (AktuellerWertMatrix == WertGesucht) {
        Gefunden = true;
        UebersetzterWert = Layout_1[c][i];
      }
    }
  }
  Gefunden = false;
}


void Tastatur::Gedrueckt(void) {
  uint8_t BitPruefer = 1;
  uint8_t PruefMaske = 0b1;
  bool Gefunden = false;

  const byte MaxPinsProPort = 9;
  const byte LetzterBitPortC = 7;
  const byte LetzterBitPortB = 13;

  for (int i = 1; Gefunden == false && i <= MaxPinsProPort; i++) {
    if (PruefMaske & PortEntprell_Array[PortGedrueckt]) {
      Gefunden = false;
    } else {
      if (PortGedrueckt == B) PinGedrueckt = i + LetzterBitPortC;
      if (PortGedrueckt == D) PinGedrueckt = i - 1;
      if (PortGedrueckt == C) PinGedrueckt = i + LetzterBitPortB;
      Gefunden = true;
    }
    PruefMaske = BitPruefer << i;
  }
}


void Tastatur::Entprellen(void) {

  unsigned long debounceDelay = 30;

  const byte MaxPrellbarerPort = 2;

  for (int i = 0; i <= MaxPrellbarerPort; i++) {
    if (PortEntprell_Array[i] != lastButtonState[i]) {

      lastDebounceTime[i] = millis();
    }

    if ((millis() - lastDebounceTime[i]) > debounceDelay) {

      if (PortEntprell_Array[i] != buttonState[i]) {
        buttonState[i] = PortEntprell_Array[i];

        if (i == B) PortB = PortEntprell_Array[i];
        if (i == C) PortC = PortEntprell_Array[i];
        if (i == D) PortD = PortEntprell_Array[i];

        aktuellerZustand = Zustand::Tastenzustand_Pruefen;
      }
    }
    lastButtonState[i] = PortEntprell_Array[i];
  }
}


void Tastatur::StateMachine(void) {

  const uint8_t UngedruecktmaskeBC = 0b111111;
  const uint8_t UngedruecktmaskeD = 0b11111111;

  uint8_t PortB_Auslesen = 0;
  uint8_t PortC_Auslesen = 0;
  uint8_t PortD_Auslesen = 0;

  switch (aktuellerZustand) {

    case Zustand::Tastenauslesen:

      PortB_Auslesen = PINB;
      PortC_Auslesen = PINC;
      PortD_Auslesen = PIND;

      PortEntprell_Array[B] = PortB_Auslesen | BitMaske_PortB;
      PortEntprell_Array[C] = PortC_Auslesen | BitMaske_PortC;
      PortEntprell_Array[D] = PortD_Auslesen | BitMaske_PortD;

      aktuellerZustand = Zustand::Entprellen;
      break;

    case Zustand::Entprellen:
      aktuellerZustand = Zustand::Tastenauslesen;
      Entprellen();
      break;

    case Zustand::Tastenzustand_Pruefen:


      if (PortB != UngedruecktmaskeBC || PortC != UngedruecktmaskeBC || PortD != UngedruecktmaskeD) {
        if (PortB != UngedruecktmaskeBC) PortGedrueckt = B;
        if (PortC != UngedruecktmaskeBC) PortGedrueckt = C;
        if (PortD != UngedruecktmaskeD) PortGedrueckt = D;
        aktuellerZustand = Zustand::Gedrueckt;
      } else {
        aktuellerZustand = Zustand::Ungedrueckt;
      }
      break;

    case Zustand::Ungedrueckt:

      aktuellerZustand = Zustand::Tastenauslesen;
      break;

    case Zustand::Gedrueckt:
      Gedrueckt();
      aktuellerZustand = Zustand ::Uebersetzen;
      break;

    case Zustand::Uebersetzen:

      Uebersetzen();
      aktuellerZustand = Zustand ::Tastenauslesen;
      break;
  }
}

````

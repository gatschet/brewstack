# Auswertung der hochgeladenen Datenblätter

Systemüberblick: [Systemarchitektur und Funktionsbeschreibung](../../docs/systemarchitektur_funktionsbeschreibung_brewstack.md)

## CoreS3-SE

Quelle: `CoreS3-SE.pdf`

- Controller: ESP32-S3, Dual-Core Xtensa LX7, 240 MHz
- Speicher: 16 MB Flash, 8 MB PSRAM
- 2,4-GHz-Wi-Fi, USB OTG und USB Serial/JTAG über USB-C
- 2-Zoll-IPS-Touchdisplay, 320 × 240 Pixel, microSD
- Strommanagement mit AXP2101 und AW9523B
- M5-Bus-Pin 28 ist als `BUS_OUT` (5 V) mit dem power-path-Schaltkreis verbunden; externe Einspeisung ist hardwareseitig vorgesehen
- Gehäusegröße: 54 × 54 × 16,5 mm
- Arbeitsstrom laut Datenblatt bei USB-Betrieb: 166,27 mA
- Der CoreS3 SE enthält keinen Akku
- Die Richtung des M5-Bus-Strompfads (`BUS_OUT_EN`) und gegebenenfalls USB-OTG-Pfad ist bei externer 5-V-Einspeisung zu beachten

### M5-Bus-5-V-Eingang laut Schaltplan

Quelle: `Sch_M5_CoreS3_SE_v1.0.pdf`

- `BUS_OUT` ist mit M5-Bus-Pin 28 verbunden.
- `BUS_5V` wird über U14 (Boost, High-active Enable) auf `BUS_OUT` gegeben.
- `BUS_OUT` wird über U19 (Low-active Enable) auf die PMU-Versorgung `AXP_PS` gegeben.
- U14 und U19 verwenden gemeinsam das Signal `BUS_OUT_EN`.
- `BUS_OUT_EN` ist **AW9523B P0_1**:
  - `BUS_OUT_EN = LOW`: U14/Boost aus, U19/PMU-Pfad an. Eine externe 5-V-Quelle an Pin 28 kann den CoreS3 versorgen.
  - `BUS_OUT_EN = HIGH`: U14/Boost an, U19/PMU-Pfad aus. Der CoreS3 gibt 5 V an den M5-Bus ab.
- `USB_OTG_EN` ist separat **AW9523B P0_5** und schaltet den USB-OTG-Strompfad.

Für Brewstack muss daher vor der externen 5-V-Einspeisung `BUS_OUT_EN` eindeutig auf `LOW` gesetzt und die USB-C-Versorgung abgezogen werden. Die Firmware darf den Pin nicht später auf `HIGH` setzen. Der 5-V-Ausgang des HDR-15-5 wird an M5-Bus-Pin 28 geführt; 0 V-5 geht an einen M5-Bus-GND-Pin.

### Relevanter M5-Bus-Pinout

| Funktion | Pin |
| :--- | :---: |
| G8 / PB_IN | 4 |
| G9 / PB_OUT | 10 |
| G17 / PC_TX | 16 |
| G18 / PC_RX | 15 |
| 3,3 V | 12 |
| NC | 25, 27, 29 |
| `BUS_OUT` / 5 V | 28 |
| BAT | 30 |
| GND | 1, 3, 5 |

Für Brewstack verwendete GPIOs:

- **G8:** SSR1-Ansteuerung über Schaltmodul Q3
- **G9:** Pumpe Ein/Aus über Schaltmodul Q1
- **G17:** reserviert für spätere K1-Nachrüstung über Schaltmodul Q2; momentan unbenutzt
- **G18:** DS18B20 1-Wire

DS18B20-GND und die Eingangsmassen (`Signal negative`) der Youmile-Module verwenden **0 V-5 / M5 GND**. Die Lastausgänge der Youmile-Module verwenden **0 V-12**; diese Masse wird optisch von der Controllerseite getrennt.

G8/G9 und G17/G18 sind laut Pinout nicht vom internen Display, Touchscreen oder System-I²C belegt. Vor dem Löten ist dies dennoch gegen die tatsächlich verwendete Modulrevision zu prüfen.

## Module Proto

Quelle: `Module_Proto.pdf`

- Reine Universalplatine für den M5-Bus
- 260 Bohrungen mit 1-mm-Lochdurchmesser
- Rastermaß 2,54 mm
- Abmessungen: 54,2 × 54,2 × 12,8 mm
- Liefert mechanischen Anschluss an den M5-Bus; es enthält keine aktive Pegelumsetzung
- G8, G9, G17 und G18 sowie 3,3 V, 5 V und GND müssen am Steckverbinder auf die Aufbauplatine verdrahtet werden

## DS18B20

Quelle: `DS18B20.pdf`

- Messbereich: −55 °C bis +125 °C
- Genauigkeit: ±0,5 °C im Bereich −10 °C bis +85 °C
- Versorgung: 3,0–5,5 V
- Digitale 1-Wire-Kommunikation
- Mehrere Sensoren können an einem Bus mit eindeutigen 64-Bit-Adressen betrieben werden
- Brewstack-Anschluss: 3,3 V, GND und DQ an G18
- DQ benötigt einen 4,7-kΩ-Pull-up nach 3,3 V
- Maximale Konvertierungsdauer bei 12 Bit: 750 ms

## Youmile Optokoppler-/MOSFET-Schaltmodul

Quelle: `B1usqe5dQmL.pdf`

- Steuereingang laut Datenblatt: 3–24 V
- Steuereingangsstrom: ca. 5 mA
- Lastspannung: 5–36 V DC
- Ausgangsstrom: unter 5 A ohne zusätzlichen Kühlkörper; Datenblatt nennt 20 A als absolutes Maximum
- Optische Trennung zwischen Eingang und Lastseite
- Leistungs-MOSFET: F5305S
- Last wird mit positiver Eingangsspannung eingeschaltet
- Geeignet für Ein/Aus- und PWM-Ansteuerung; Brewstack verwendet den Eingang nur digital

### Anschluss

- `Signal positive`: GPIO
- `Signal negative`: Steuerseiten-GND
- `DC+` / `DC-`: 12-V-Eingang (+12 V / 0 V-12)
- `OUT+`: geschaltetes +12 V zur Last (High-Side-Schalter, P-MOSFET)
- `OUT-`: auf der Platine direkt mit `DC-` verbunden (gemeinsame Masse); Last − an `OUT-` oder 0 V-12
- Freilaufdiode bei induktiver Last: Kathode an `OUT+`, Anode an 0 V-12

## Weitere bestätigte Versorgungsangaben

- USB-C ist der normale 5-V-Versorgungsweg; beim externen 5-V-Betrieb über Pin 28 darf USB-C nicht gleichzeitig einspeisen.
- PORT.A (HY2.0-4P) führt ebenfalls 5 V und GND; Belegung: Schwarz = GND, Rot = 5 V, Gelb = G2, Weiß = G1.
- Die 5-V-Belastbarkeit von PORT.A beträgt laut Produktdatenblatt bis 680 mA bei USB-Versorgung bzw. 940 mA bei Akkuversorgung. Brewstack verwendet PORT.A nicht zur Versorgung.
- Pin 30 (`BAT`) ist für einen externen Akku vorgesehen; im CoreS3 SE ist kein Akku eingebaut.

### Noch zu verifizieren

Das Datenblatt zeigt am Eingang einen 2,2-kΩ-Widerstand und nennt ungefähr 5 mA bei einem Eingang von 3–24 V. Deshalb ist ein sicherer Betrieb eines ESP32-GPIOs mit 3,3 V noch nicht allein aus dem Datenblatt garantiert. Vor dem festen Aufbau prüfen:

1. Schaltet der jeweilige Kanal bei 3,3 V zuverlässig ein?
2. Ist der GPIO-Laststrom innerhalb der ESP32-Grenzen?
3. Bleibt der Ausgang beim Reset und im Boot sicher ausgeschaltet?
4. Sind Ausgangsschema und Massebelegung des konkret gelieferten Moduls identisch zum Datenblatt?

Die Module werden aktuell für Q1 Pumpe und Q3 SSR-Eingang verwendet. Q2, G17 und eine 1N4007 sind für eine spätere K1-Nachrüstung reserviert. Die Pumpe wird nur Ein/Aus geschaltet; die Durchflussregelung erfolgt mechanisch über das Kugelventil.

## Weiterhin offene Daten

- K1 ist bewusst vorerst nicht eingeplant. Es bleibt als spätere unabhängige mechanische Abschaltung gegen einen leitend ausgefallenen SSR reserviert; dann sind ein konkretes 12-V-Relais sowie die Kontakte A1/A2 und 13/14 zu spezifizieren.
- Das tatsächlich gelieferte Youmile-Modul muss mit der bildbasierten PDF verglichen werden.
- Die externe 5-V-Einspeisung des CoreS3 SE über den M5-Bus ist durch den Schaltplan bestätigt. Vor Einsatz ist mit der tatsächlich geladenen Firmware zu messen oder zu prüfen, dass AW9523B `P0_1 / BUS_OUT_EN` dauerhaft `LOW` ist.
- Die elektrische 12-V-Seite und die 5-V-Controllerseite bleiben an ihren DC-Ausgängen getrennt; die Schaltmodule bilden die galvanisch getrennte Steuerverbindung.

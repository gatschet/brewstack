# Systemarchitektur & Funktionsbeschreibung: `brewstack`

## 1. Gesamtkonzept: K-RIMS & BIAB in einem Kessel
`brewstack` ist eine kompakte, automatisierte **1-Kessel-Brauanlage (Single-Vessel)** nach dem **K-RIMS-Prinzip** (*Kettle Recirculating Infusion Mash System*) kombiniert mit **BIAB** (*Brew in a Bag*).

Statt mehrerer Töpfe, Panzerschläuche oder Läuterhexe arbeitet das System mit einem einzigen Einkochautomaten, in dem sowohl gemaischt als auch (nach dem Ziehen des Maischesacks) der Hopfen gekocht wird:
* **BIAB übernimmt die Fest-Flüssig-Trennung:** Der geschrotete Malzanteil befindet sich vollständig in einem feinmaschigen Polyester-Maischesack (**The Brew Bag 35 L**). Dadurch bleibt die außerhalb des Sacks zirkulierende Würze frei von Spelzen und Schrotpartikeln.
* **K-RIMS sorgt für Temperaturhomogenität:** Eine lebensmittelechte 12V-Umwälzpumpe saugt während des Maischens kontinuierlich Würze am unteren Kesselauslauf ab und führt sie oben wieder über das Malzbett zurück. Gleichzeitig regelt ein **M5Stack-Controller** per **Zweipunktregelung mit Hysterese** und **Solid-State-Relais (SSR)** die Bodenheizung des Kessels. Dadurch entstehen keine lokalen Überhitzungen (Anbrennen am Kesselboden) und alle Maischerasten werden gradgenau gehalten.

---

## 2. Mechanischer & Hydraulischer Aufbau (Ohne Bohren)

### Braukessel & BIAB-Einsatz
* **Basisgerät:** **ProfiCook PC-EKA 1283** (Edelstahl, 32 Liter Volumen, $\varnothing 37 \times 30\text{ cm}$, $2100\text{ W}$ Heizleistung laut Händlerangaben, Heizung unter dem Boden). Entscheidend ist der rein **analoge Thermostat** ($30\text{–}100\,^\circ\text{C}$): Er wird auf Maximum gestellt und extern über den Schaltschrank ein- und ausgeschaltet – ohne Elektronik-Reset oder Pieptöne bei Stromunterbrechung. Er bleibt als **unabhängige Temperaturbegrenzung** in Serie aktiv.
  * ⚠️ *Zu prüfen:* Schaltet der Thermostat auf Max. knapp unter $100\,^\circ\text{C}$ periodisch ab (→ schwaches Kochen)? Hat das Gerät einen mechanischen Timer, der nach Ablauf abschaltet?
* **Bodenschutz:** Auf dem Kesselboden liegt ein **Edelstahl-Abstandsgitter / Dämpfeinsatz** (ca. $2\text{–}3\text{ cm}$ hoch, **Ø 33–35 cm**, damit der Sack auch am Rand nicht auf dem beheizten Boden liegt). Es verhindert, dass der Maischesack beim Aufheizen direkt auf der heißen Heizfläche aufliegt. Der Auslauf muss **unterhalb der Gitter-Oberkante** ansaugen (sonst saugt sich der Sack an den Auslauf).
* **Maischesack:** **The Brew Bag 35 L** ($\varnothing 36 \times 43\text{ cm}$, $100\,\%$ Polyester mit außenliegenden Nähten und eingenähten Polypropylen-Tragegurten) sitzt nahezu bündig im $37\text{ cm}$ breiten Kessel und wird oben über den Kesselrand umgeschlagen.

### Kesseldurchführung & Auslaufhahn (3/8" im bestehenden 18-mm-Loch)

> ⏸️ **Vorläufig / zurückgestellt** (siehe BOM Abschnitt 2): Zuerst Durchflusstest mit dem Originalhahn. Varianten: (a) Originalhahn behalten, (b) Mini-Kugelhahn wie unten beschrieben – nur wenn Gewindelänge ≥ 12 mm und Durchgang ≥ 8 mm, (c) Schottverschraubung (Langnippel G 3/8" + 2 Muttern) mit 3/8"-Kugelhahn mit vollem Durchgang, optional innen Winkel als Steigrohr nach unten. Alle Gewinde **BSP/G, nicht NPT**.

Um die Kesselwand nicht anbohren zu müssen, nutzt der Umbau exakt die vorhandene **18-mm-Bohrung** des originalen Kunststoffhahns:
1. Ein **3/8"-Edelstahl-Mini-Kugelhahn** (`SUS304`, PN63, bis $120\,^\circ\text{C}$, Außengewinde $\varnothing 16{,}7\text{ mm}$) wird von außen durch das 18-mm-Loch gesteckt.
2. **Abdichtung:** Jeweils eine weiche **Silikon-Flachdichtung bzw. O-Ring mit ID ≈ 17 mm** (AD 26–30 mm) liegt außen und innen flach an der Kesselwand an. *(Normale „3/8"“-Scheiben haben ID ≈ 10 mm und passen nicht über das 16,7-mm-Gewinde.)*
3. **Konterung:** Auf der Kesselinnenseite wird der Hahn mit einer flachen **3/8"-Edelstahl-Sechskant-Kontermutter** gekontert.
4. **Schlauchanschluss:** In das 3/8"-Innengewinde des Kugelhahns ist mit PTFE-Dichtband ein **Edelstahl-Schlauchstutzen (3/8" AG × $\varnothing 12\text{ mm}$)** eingeschraubt.

### Würzekreislauf (K-RIMS-Verrohrung)
* **Leitungen:** Hitzebeständige, lebensmittelechte **Silikonschläuche ($12 \times 16\text{ mm}$, Innendurchmesser $12\text{ mm}$)**, gesichert mit Edelstahl-Schlauchschellen. Saugseite besser dickwandig ($12 \times 18$), damit der Schlauch heiß unter Unterdruck nicht kollabiert.
* **Umwälzpumpe:** Eine bürstenlose **12V-DC-Umwälzpumpe** (lebensmittelecht, temperaturfest bis $100\,^\circ\text{C}$, 1/2"-Anschlüsse) wird **unterhalb des Kesselauslaufs** positioniert, da sie nicht selbstansaugend ist und durch die Schwerkraft geflutet anläuft.
* **Anschlüsse:** Pumpe hat 1/2" AG → Saugseite Tülle mit **1/2" IG / Überwurfmutter**; Drosselhahn (IG × IG) direkt auf den Pumpenausgang, danach Tülle 1/2" AG.
* **Rücklauf:** Schlauchende mit Randhalterung bzw. Edelstahlbogen **unter dem Flüssigkeitsspiegel** einleiten (kein Plätschern → kein Schäumen/Sauerstoffeintrag, keine Kanalbildung).
* **Temperaturmessstelle:** T-Stück mit Tauchhülse im Rücklauf (misst die gemischte Würze; siehe Abschnitt 7).
* **Durchflussregelung:** Auf der **Druckseite** nach der Pumpe sitzt ein **1/2"-Edelstahl-Kugelhahn (U.S. Solid)** als Drosselventil. Gedrosselt wird grundsätzlich hinter der Pumpe (nie auf der Saugseite), um Kavitation zu vermeiden und den Rückfluss sanft an das Filterverhalten des Maischesacks anzupassen.

---

## 3. Elektrischer Aufbau & Steuerung (Schaltschrank)

Alle elektrischen Komponenten sind berührungssicher in einem spritzwassergeschützten **IP67-Verteilerkasten** auf **35-mm-Hutschienen (DIN-Rail)** untergebracht:

* **Zentrale Steuerung (M5Stack CoreS3 SE, ohne Akku):** Übernimmt die komplette Ablaufsteuerung (Maischerasten mit Zeit- und Temperaturprofilen), die Display-Anzeige, die Hysterese-Regelung sowie das Schalten von Heizung und Pumpe.
* **Temperaturmessung (DS18B20):** Ein wasserdichter **DS18B20-Temperatursensor** in einer Edelstahl-Tauchhülse (inkl. $4{,}7\text{ k}\Omega$-Pull-Up-Widerstand) erfasst kontinuierlich die Ist-Temperatur der Würze (im Zirkulationsstrom bzw. Kessel) und liefert sie digital an den M5Stack.
* **Leistungsteil 230V (Heizung):** Ein **Solid State Relais (SSR-40DA)** mit montiertem Kühlkörper schaltet die $2100\text{ W}$ (ca. $9{,}1\text{ A}$) des Einkochers geräuschlos und verschleißfrei (Ein/Aus-Schalten per Hysterese). Der Einkocher wird über eine im Schaltschrank verbaute **CH-Typ-13-Einbausteckdose ($10\text{ A}$)** angeschlossen.
* **Niederspannungsteil 12 V / 5 V:** Ein Hutschienen-Schaltnetzteil **Mean Well HDR-30-12** ($12\text{ V DC}$, $2\text{ A}$, $24\text{ W}$) versorgt Umwälzpumpe und SSR-Steuereingang. Ein getrenntes **Mean Well HDR-15-5** ($5\text{ V DC}$, $12\text{ W}$) versorgt den M5Stack über den M-Bus. Zwei Youmile Optokoppler-/MOSFET-Schaltmodule treiben Pumpe und SSR-Eingang an. Q2/G17 bleibt für eine spätere K1-Nachrüstung reserviert. Details siehe Abschnitt 6.
* **Sicherheit & Steckverbindungen:** Ein **2-poliger Hauptschalter / Not-Aus ($16\text{ A}$)** trennt L und N allpolig vom Netz. Nach außen führen robuste **GX12/GX16-Einbausteckverbinder** (3-polig für den DS18B20-Sensor, 2-polig für die 12V-Pumpe), sodass Kessel und Schaltschrank zum Reinigen und Verstauen jederzeit schnell getrennt werden können.

---

## 4. Ablauf eines Brautags mit der Anlage

1. **Vorbereitung & Einmaischen:** Kessel mit Hauptguss füllen, Abstandsgitter einlegen, Brew Bag einhängen und über den Kesselrand spannen. M5Stack auf Einmaischtemperatur heizen lassen, Malzschrot einrühren und klumpenfrei vermischen.
2. **Automatisiertes Maischen (K-RIMS):** Den 3/8"-Auslaufhahn öffnen, die 12V-Pumpe starten und den Durchfluss über den 1/2"-Kugelhahn auf der Druckseite so einregeln, dass ein ruhiger, gleichmäßiger Kreislauf entsteht. Der M5Stack fährt nun automatisch alle programmierten Maischerasten (z. B. Eiweißrast, Maltoserast, Verzuckerungsrast, Abmaischen bei $78\,^\circ\text{C}$) ab.
3. **Abläutern (BIAB-Lift):** Nach dem Abmaischen die Pumpe stoppen, den Brew Bag an den Gurten aus dem Kessel heben, abtropfen lassen (optional Nachguss über den Sack geben) und den Treber direkt kompostieren.
4. **Hopfenkochen:** Der Kessel ist jetzt frei vom Maischesack. Der M5Stack schaltet auf Kochmodus ($100\,\%$ Leistung bzw. gewünschte Kochintensität) für das $60\text{–}90$-minütige Hopfenkochen.
5. **Kühlen & Ausschlagen:** Nach Kochende Würze kühlen (z. B. per Eintauchkühler) und über den 3/8"-Edelstahlhahn (oder per Pumpe) sauber in den Gärbehälter abfüllen.
---

## 5. Hydraulikschema

![Rohrleitungsschema Seitenansicht](../hardware/schematics/hydraulik.svg)

*Quelle: [`hardware/schematics/hydraulik.py`](../hardware/schematics/hydraulik.py) (Schemdraw, massstäblich). Messwerte oben im Skript eintragen (`H_AUSLAUF`, `H_GITTER`, …) und neu erzeugen mit `.venv/bin/python hardware/schematics/hydraulik.py`; die Zeichnung prüft dabei automatisch Auslauf- vs. Gitterhöhe, Pumpenlage und Gitterdurchmesser. Übersicht: [Mermaid-Flussdiagramm](diagrams/hydraulik.mmd)*

---

## 6. Elektrisches Schema

### 6.1 Leistungsteil 230 V

![Leistungsteil 230 V](../hardware/schematics/leistung_230v.svg)

*Quelle: [`hardware/schematics/leistung_230v.py`](../hardware/schematics/leistung_230v.py) (Schemdraw), neu erzeugen mit `.venv/bin/python hardware/schematics/leistung_230v.py`. Übersicht: [Mermaid-Blockschaltbild](diagrams/elektro_230v.mmd)*

* **K1 vorerst nicht verbaut:** Das SSR hängt damit direkt am Hauptschalter S1 und der Heizausgangs-Dose. Ein leitend ausgefallenes SSR kann softwareseitig nicht getrennt werden; nur S1 trennt dann die Heizung. K1 bleibt als empfohlene spätere Nachrüstung dokumentiert.
* **SSR1:** ≈ 9,1 A Dauerstrom → ca. 11–15 W Verlustleistung. Der bestellte Yofuly SSR-40DA besitzt einen mitgelieferten Kühlkörper; dessen tatsächliche Wärmeabfuhr im belasteten Betrieb prüfen. IP67-Kunststoffgehäuse und interne Kühlkörperanordnung führen Wärme nur begrenzt ab.
* **Kabelverschraubungen** (M20 Netz, M16/M20 Abgang Einkocher falls nicht über Einbaudose) für Zugentlastung und den IP67-Aufbau.

### 6.2 Niederspannung 12 V / 5 V

![Treiberstufen 12 V und DS18B20](../hardware/schematics/treiber_12v.svg)

*Quelle: [`hardware/schematics/treiber_12v.py`](../hardware/schematics/treiber_12v.py) (Schemdraw), neu erzeugen mit `.venv/bin/python hardware/schematics/treiber_12v.py`. Übersicht mit getrennten 12-V- und 5-V-Netzteilen: [Mermaid-Blockschaltbild](diagrams/elektro_12v_5v.mmd)*

* Der CoreS3-SE-Schaltplan bestätigt externe 5-V-Einspeisung über M5-Bus Pin 28 (`BUS_OUT`), bezogen auf GND an den Pins 1, 3 oder 5: `BUS_OUT_EN` am AW9523B P0_1 muss dazu dauerhaft `LOW` sein (`HIGH` schaltet den internen Boost-Ausgang auf den Bus). `USB_OTG_EN` liegt separat an P0_5. M5Stack nicht gleichzeitig über USB und M-Bus-5V speisen; zum Flashen 5-V-Einspeisung trennen oder OTA nutzen.
* Die 3,3-V-GPIO-Kompatibilität und der Eingangsstrom der Youmile-Module sind vor dem Anschluss anhand des Moduldatenblatts bzw. durch eine Messung am 12-V-Prüfaufbau zu verifizieren. Die Pumpe wird elektrisch nur Ein/Aus geschaltet; ihr Durchfluss wird am mechanischen Kugelventil eingestellt.
* Beide Netzteile teilen sich nur die 230-V-Einspeisung. Ihre DC-Ausgänge bleiben getrennt; auf der 12-V-Seite bezeichnet **0 V-12** die Lastmasse, auf der Controllerseite **0 V-5** die Masse des M5Stack. Die Optokopplung der Schaltmodule trennt diese Steuer- und Lastseiten.
* GX12/GX16 nur für 12 V und Sensor, nie für 230 V.

---

## 7. Pinbelegung (Vorschlag)

> **Controller:** M5Stack **CoreS3 SE** (ESP32-S3, BOM Pos. 15). Genutzt werden die Pins von Port B (G8/G9) und Port C (G17/G18), die auch auf dem M-Bus liegen und so über das Proto-Modul erreichbar sind. Keiner davon ist ein Strapping-Pin des ESP32-S3 (G0, G3, G45, G46). Belegung vor dem Löten gegen die offizielle Pinmap prüfen.

| Funktion | GPIO / Port | M5-Bus-Pin | Bemerkung |
| :--- | :--- | :---: | :--- |
| 5-V-Einspeisung | — | 28 | `BUS_OUT` vom HDR-15-5; AW9523B P0_1 / `BUS_OUT_EN` dauerhaft LOW |
| Controller-Masse | — | 1, 3 oder 5 | GND / 0 V-5 für CoreS3, DS18B20 und Youmile-Signaleingänge |
| 3,3-V-Versorgung DS18B20 | — | 12 | 3,3 V vom CoreS3 |
| DS18B20 1-Wire (T1, optional T2) | G18 (Port C) | 15 | 4,7 kΩ Pull-up auf 3,3 V; mehrere Fühler am selben Bus möglich |
| SSR1 (Heizung, Ein/Aus) | G8 (Port B) | 4 | über Schaltmodul Q3; 3,3-V-Ansteuerung prüfen |
| Pumpe Ein/Aus | G9 (Port B) | 10 | über Schaltmodul Q1; Durchflussregelung ausschließlich am Kugelventil auf der Druckseite |
| Reserve K1-Nachrüstung | G17 (Port C) | 16 | Q2 und 1N4007 reserviert; K1 vorerst nicht verbaut |
| Durchflusssensor (optional) | G10, Vorschlag | 2 | Verfügbarkeit und Pull-up vor Festlegung prüfen |
| Strommessung Heizkreis (optional) | ADC, tbd | tbd | G10 ist ADC-fähig; konkrete Belegung vor Festlegung prüfen |
| Reserve I²C (Port A) | G2 / G1 | 19 / 20 | Erweiterungen (ADC, Display, …) |

Vermeiden: Strapping-Pins G0, G3, G45, G46 sowie intern belegte Pins (Display, Touch, Audio, interner I²C).

---

## 8. Firmware: Funktionsbeschreibung

### 8.1 Zustandsautomat

📊 **Diagramm:** [Zustandsautomat Firmware](diagrams/firmware_zustaende.mmd)

* **HEATUP(n):** Heizung dauerhaft an bis zur Rast-Solltemperatur, Pumpe läuft. Rastzeit startet bei Ist ≥ Soll − 0,5 K.
* **REST(n):** Hysterese hält Temperatur, Restzeit-Anzeige, Alarm vor Rastende optional.
* **BAG_LIFT:** Pumpe und Heizung aus, wartet auf Bestätigung (Sack gezogen, Auslauf zu).
* **BOIL:** **keine Regelung** (Fühler im Rücklauf misst bei stehender Pumpe nichts Repräsentatives) → feste Leistungsvorgabe (100 % bzw. einstellbar), Timer, Alarme für Hopfengaben.

### 8.2 Regelung

* Zweipunktregelung mit Hysterese: Heizung ein bei Ist < Soll − Δein, aus bei Ist ≥ Soll − Δaus (beide Schwellen einstellbar).
* Δaus > 0 berücksichtigt das Nachheizen der Bodenheizung (viel Totzeit) und begrenzt das Überschwingen; Werte mit Wasser ermitteln.
* Mindest-Schaltabstand (z. B. 5 s), damit das SSR nicht flattert.
* Bei Bedarf später auf PID mit Slow-PWM erweiterbar; die Hardware (SSR) ist dafür bereits geeignet.
* Regelung nur bei laufender Pumpe zulässig (Messstelle im Rücklauf).

### 8.3 Sicherheitsfunktionen

| Fall | Erkennung | Reaktion |
| :--- | :--- | :--- |
| Fühlerfehler | CRC-Fehler, −127 °C, 85 °C-Startwert, > 5 s keine Messung | Heizung aus, ERROR |
| Keine Erwärmung | > 10 min Stellgröße 100 %, ΔT < 1 K | ERROR (Fühler nicht in Würze, Thermostat/SSR/Heizung defekt) |
| Übertemperatur Maische | Ist > Soll + 5 K | Heizung aus; bei leitend ausgefallenem SSR sofort S1 öffnen |
| Pumpe / Durchfluss | (optional Durchflusssensor) Durchfluss < Minimum | Heizung sperren, Pumpe pausieren, Alarm (Sack angesaugt) |
| Firmware hängt | ESP32 Task-Watchdog → Reset; SSR-Steuereingang muss sicher inaktiv werden | ohne K1 keine unabhängige mechanische Abschaltung; S1 als Notfalltrennung |
| Neustart / Netzausfall | Zustand im NVS | **kein automatisches Wiederanlaufen der Heizung**; Fortsetzen nur nach Quittierung |

### 8.4 Bedienung & Daten

* Touch-Display (CoreS3 SE): Profil wählen, Start/Pause, Quittieren. Physische Bedienung (Encoder/Taster über Port A) folgt später.
* Rastprofile als JSON (SD-Karte oder per WLAN).
* Optional: Weboberfläche, MQTT (Home Assistant/Grafana), CSV-Log pro Sud, OTA-Update.

---

## 9. Offene Punkte

- [ ] Kochtest mit Wasser: Kocht der Einkocher mit Thermostat auf Max. durchgehend?
- [ ] Mechanischer Timer am Gerät vorhanden?
- [ ] Steckertyp des Einkochers (T12 vs. Schuko)
- [ ] Auslauf: Durchflusstest Originalhahn, Lochhöhe → Variante a/b/c festlegen
- [ ] Pumpe: konkretes Modell (Strom, Förderhöhe und Dauertemperatur) nach Lieferung verifizieren
- [x] M5Stack-Variante festgelegt: CoreS3 SE → Pinbelegung vor dem Löten gegen offizielle Pinmap prüfen
- [ ] K1 als spätere unabhängige mechanische Heizungsfreigabe nachrüsten
- [ ] Später: physische Bedienung (Encoder oder IP65-Taster über I²C Port A) und Display-Ausschnitt mit Dichtrahmen
- [ ] SSR-Fabrikat und Kühlkonzept

Alle Komponenten aus Abschnitt 5–7 sind in der BOM erfasst (Pos. 26–38).

# Bill of Materials (BOM)

**Projekt:** `brewstack` (K-RIMS & BIAB Brauanlage auf Basis ProfiCook PC-EKA 1283)  
**Stand:** 04.12.2026
**Referenz:** Schaltpläne in `hardware/schematics/`, Architektur in `docs/systemarchitektur_funktionsbeschreibung_brewstack.md`

**Status:** Bestellt = Bestellung aufgegeben · Fixiert = entschieden · **Offen** = Produkt noch wählen · Prüfen = vor Bestellung verifizieren · Zurückgestellt = erst nach Test bestellen · Optional

---

## 1. Braukessel & BIAB-Filterung

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 1 | **ProfiCook PC-EKA 1283** Einkochautomat | 1 Stk. | **Bestellt** | 2100 W, 32 L (Ø 37 × 30 cm), analoger Thermostat 30–100 °C, Warmhaltefunktion, Timer, bestehende 18-mm-Bohrung. *Prüfen: Timer mechanisch oder elektronisch, Dauerstellung? Kocht auf Max. durch? Stecker (Amazon.de → vermutlich Schuko)?* | Amazon.de |
| 2 | **The Brew Bag 30–40 L** Maischesack | 1 Stk. | **Bestellt** | Art.-Nr. SA1801; Maischesack für 30–40-L-Kessel | Brau- und Rauchshop |
| 3 | **Einlegerost / Abstandsgitter** (im Lieferumfang PC-EKA 1283) | 1 Stk. (inkl.) | Fixiert | Bereits beim Einkochautomat enthalten; nach Auspacken prüfen: Material hitzefest, keine scharfen Drahtenden (Schutz Maischesack), Höhe über Auslauf | Im Lieferumfang Pos. 1 |


## 2. Kessel-Auslaufhahn (3/8" für 18-mm-Bohrung ohne Bohren)

> ⏸️ **Pos. 4–8 zurückgestellt – erst nach dem Test mit dem Originalhahn bestellen** (Durchfluss mit Schwerkraft ≥ 3–4 L/min, Lochhöhe, Wandstärke messen). Geplante Variante: Schottverschraubung + Kugelhahn. Alle Gewinde **BSP/G, nicht NPT**.

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 4 | **3/8" Edelstahl-Schottverschraubung** (Weldless Bulkhead) | 1 Stk. | Zurückgestellt | 3/8" AG (Ø 16,7 mm) mit langem Gewinde (≥ 15 mm) inkl. Kontermutter – passt ohne Bohren ins 18-mm-Loch | Braushop / Amazon.de |
| 5 | **TopHomer Mini-Kugelhahn 3/8" IG × AG** | 1 Stk. | Zurückgestellt | SUS304, PN63, bis 120 °C; freier Durchgang ≥ 8 mm prüfen. Alternative: 3/8" IG × IG mit vollem Durchgang | [Amazon.de](https://www.amazon.de/gp/product/B0F6SZRQ38/ref=sw_img_1?smid=&th=1) |
| 6 | **QUARKZMAN Sechskant-Kontermutter 3/8" IG** | 1 Pack | Zurückgestellt | 304 Edelstahl (DN10, 5er-Pack), Gegenmuttern innen/außen | [Amazon.de](https://www.amazon.de/gp/product/B0D9QHPZBD/ref=ewc_pr_img_3?smid=A1O6DRQQGB6QVP&th=1) |
| 7 | **Silikonringe / Flachdichtungen** | 1 Sortiment | **Bestellt** | Litorange-Sortiment, 190 Stück, gemischte Größen. Benötigte Dichtungen passend zu 1/2"-, 3/8"- und übrigen Verschraubungen auswählen; Montage erst nach Auslaufkonzept | Amazon.de |
| 8 | **Edelstahl-Schlauchstutzen 3/8" × Ø 12 mm** | 1 Stk. | Zurückgestellt | ⚠️ **Gewindeart nach freiem Hahnende:** Mini-Hahn IG × AG auf der Schottverschraubung → freies Ende ist **AG** → Tülle mit **3/8" IG** (Überwurf). Nur bei Hahn IG × IG passt Tülle mit AG | [Amazon.de](https://www.amazon.de/gp/product/B0HH96RK23/ref=ewc_pr_img_1?smid=A18DUTCOJ71Q5P&th=1) |
| 9 | **PTFE-Gewindedichtband** (Teflonband) | 1 Pack | **Bestellt** | 5 Rollen, 12 mm × 0,1 mm × 12 m, für alle 3/8"- und 1/2"-Gewindeverbindungen | Amazon.de |

## 3. Verrohrung, Pumpe & Zirkulation (K-RIMS)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 10 | **12V DC Umwälzpumpe (18 W, bürstenlos, ohne Stecker)** | 2 Stk. | **Bestellt** | 12 V DC, 18 W (≈ 1,5 A), 1/2" AG, Lebensmittelanwendung; ein Exemplar vorgesehen, eines Reserve. Temperaturangabe und Material vor Einbau prüfen. Schaltung über Q1 nur Ein/Aus; Durchflussregelung mechanisch über Pos. 11. Nicht selbstansaugend → unterhalb Auslauf | Amazon.de |
| 11 | **U.S. Solid 1/2" Edelstahl-Kugelhahn** IG × IG | 1 Stk. | **Bestellt** | DN15, 304 Edelstahl, G-Gewinde, Vollanschluss; Durchfluss-Drossel direkt auf dem Pumpenausgang. Pumpe wird elektrisch nur mit 0 oder 100 % betrieben | Amazon.de |
| 12 | **Edelstahl-Schlauchstutzen 12 mm × 1/2"** | 6 Stk. | **Bestellt** | 1× 2er-Pack mit G-1/2"-Außengewinde und 2× 2er-Pack mit 1/2"-Innengewinde. Für den Aufbau passende Tüllen verwenden; übrige Reserve | Amazon.de |
| 13 | **Silikonschlauch** (lebensmittelecht) | 6 m | **Bestellt** | 2× 3 m, 12 × 16 mm, flexibel und lebensmittelecht; Temperatureignung vor Heißbetrieb prüfen | Amazon.de |
| 26 | **Silikonschlauch dickwandig 12 × 18 mm** | 1 m | Optional | Saugseite (Auslauf → Pumpe); kollabiert heiß unter Unterdruck nicht | Amazon.de / Braushop |
| 14 | **Bolatus Edelstahl-Schlauchschellen** | 1 Pack | **Bestellt** | 10 Stück, 304 Edelstahl, Spannbereich 12–20 mm | Amazon.de |
| 27a | **Edelstahl-Tauchhülse G 1/2" (30 mm, 2er-Pack)** | 1 Pack | Zurückgestellt | Edelstahl, G 1/2" AG (BSP), Länge 30 mm, Außen-Ø 8 mm, Innen-Ø 6 mm (spielfrei für DS18B20); 2. Hülse Reserve / Kessel | [Amazon.de](https://www.amazon.de/dp/B0CSS98VBT) |
| 27b | **1/2" Edelstahl-T-Stück + 2× Schlauchtülle 12 mm** | 1 Set | Zurückgestellt | 1× T-Stück 1/2" IG (3× BSP/G) + 2× Schlauchtülle 12 mm × 1/2" AG für Rücklauf-Messstelle (Gewinde mit PTFE-Band) | Braushop / Amazon.de |
| 28 | **Edelstahlrohr 304 (Ø 12 × 10 mm, 250 mm)** | 1 Stk. | **Bestellt** | Gerades Kapillarrohr als Rücklauf-Lanze am Ende des 12-mm-Silikonschlauchs (taucht in die Maische ein; Schnittkanten kurz entgraten) | Amazon.de |

## 4. Sensorik & Steuerung (M5Stack)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 15 | **M5Stack CoreS3 SE ESP32-S3 IoT Entwicklungs-Kit** | 1 Stk. | **Bestellt** | Art.-Nr. 423872; ESP32-S3, fester Schaltschrank-Einbau ohne LiPo. Pins: Port B (G8/G9), Port C (G17/G18) | Bastelgarage.ch |
| 16 | **M5Stack Proto Module mit Extension / Bus Socket** | 1 Stk. | **Bestellt** | Art.-Nr. 420987; Lochraster für Schaltmodule, Pull-Up 4,7 kΩ und Verkabelung (→ `treiber_12v.py`) | Bastelgarage.ch |
| 17 | **M5Stack DIN-Rail Base** | 1 Stk. | Optional | Hutschienen-Halterung. *Prüfen: hat sie einen 12-V-Eingang mit eigenem Wandler? → dann entfällt Pos. 30* | Bastelgarage.ch |
| 18 | **DS18B20 Temperaturfühler** (wasserdicht, geschirmt, 3 m) | 1 Stk. | **Bestellt** | Art.-Nr. 420557; Edelstahlhülse, 3-m-geschirmtes Kabel. Optional später 1 weiterer Fühler (Kessel) zur Plausibilisierung | Bastelgarage.ch |
| 19 | **Solid State Relais SSR-40DA + Kühlkörper** | 3 Stk. | **Bestellt** | Yofuly, Eingang 3–32 V DC, Ausgang 24–380 V AC, 40 A; nur ein Exemplar vorgesehen, zwei Reserve. Kühlkörper montieren und Wärme nach Lastprüfung beurteilen | Amazon.de |
| 20 | **Mean Well HDR-30-12 Hutschienen-Netzteil** | 1 Stk. | **Bestellt** | 12 V DC, 2 A, 24 W; versorgt Pumpe und SSR-Steuereingang. Maximale Last im Betrieb prüfen | Amazon.de |
| 29 | **K1 Freigabe-Relais** 12 V DC Spule, 1 Schliesser 16 A AC1 | 1 Stk. | Zurückgestellt | Vorerst nicht eingebaut. Später als unabhängige mechanische Abschaltung in Serie zum SSR nachrüstbar (SSR kann leitend ausfallen) | Elektronikhandel |
| 30 | **Mean Well HDR-15-5 Hutschienen-Netzteil** | 1 Stk. | **Bestellt** | 5 V DC, 12 W; Versorgung des CoreS3 über M5-Bus Pin 28 (`BUS_OUT`), 0 V an Pin 1, 3 oder 5. AW9523B `BUS_OUT_EN` dauerhaft LOW; keinen gleichzeitigen USB-C-Anschluss verwenden | Amazon.de |
| 31 | **Youmile Optokoppler-/MOSFET-Schaltmodule** | 5 Stk. | **Bestellt** | DC 5–36 V; Q1 Pumpe (Ein/Aus) und Q3 SSR-Eingang aktiv, übrige drei Module Reserve bzw. Reserve für spätere K1-Nachrüstung Q2. Vor Anschluss 3,3-V-GPIO-Kompatibilität und Eingangsstrom prüfen | Amazon.de |
| 32 | **Fasizi Gleichrichterdioden-Sortiment** | 1 Set | **Bestellt** | 100 Stück: 25× 1N4148, 25× 1N4007, 10× 1N5819, 10× 1N5399, 10× FR107, 10× FR207, 5× 1N5408, 5× 1N5822. Einsatz D1 Pumpe: 1N5822; 1N4007 für spätere K1-Spule | Amazon.de |
| 33 | **Widerstände** (Metallfilm, 0,25 W) | 1 Sortiment | **Bestellt** | ELEGOO-Sortiment, 525 Stück. Benötigt wird 1× 4,7 kΩ (1-Wire, falls nicht beim Fühler); weitere Werte nur nach Datenblatt der Schaltmodule | Amazon.de |

## 5. Schaltschrank & Elektrik

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 21 | **EYPINS Verteilerkasten IP67** | 1 Stk. | **Bestellt** | ABS-Kunststoff, 30 × 30 × 17 cm, mit Montagezubehör; Ausschnitt/Fenster für CoreS3-Display einplanen | Amazon.de |
| 43 | **Greluma Hutschienen** | 1 Pack | **Bestellt** | 3 Stück Aluminium-DIN-Schiene, 30 cm, 35 × 7,5 mm, 1,2 mm dick | Amazon.de |
| 22 | **230V Einbausteckdose (CH Typ 13, 10A)** + Zuleitung T12 | 1 Set | Fixiert | 2100 W ≈ **9,1 A** → T13 10 A ok; Zuleitung 3 × 1,5 mm² | Elektrohandel CH |
| 23 | **Hauptschalter / Not-Aus-Schalter** | 1 Stk. | **Offen** | 2-polig, 16 A, Schalttafeleinbau (allpolige Trennung L + N) | Elektrohandel / Amazon |
| 34 | **F1 Sicherungshalter + Feinsicherung 5×20 1 A träge** | 1 Set | Fixiert | Hutschienen-Sicherungsklemme, Absicherung Netzteil-Zuleitung | Elektrohandel |
| 35 | **F2 Sicherung 12 V, 2 A** | 1 Set | **Offen** | Hutschienen-Sicherungsklemme 5×20 oder Kfz-Flachsicherungshalter; auf 12-V-Seite des 2-A-Netzteils auslegen | Elektrohandel |
| 36 | **Kabelverschraubungen** M20 / M16 (IP68) | 1 Set | Fixiert | Zugentlastung Netzzuleitung + Sensor-/Pumpenkabel falls nicht über GX | Elektrohandel |
| 37 | **PE-Klemme / Schutzleiterschiene** | 1 Stk. | Fixiert | Hutschienen-Schutzleiterklemme; PE zu Dose, Netzteil, SSR-Kühlkörper | Elektrohandel |
| 38 | **Wärmeleitpad / -paste** | 1 Stk. | Fixiert | SSR auf Kühlkörper | Elektronikhandel |
| 24 | **GX12 / GX16 Einbau-Steckverbinder** | 1 Set | **Offen** | 1× 3-polig (DS18B20), 1× 2-polig (12V Pumpe) – **nur Kleinspannung** | Amazon.de / Elektronik |
| 25 | **Verdrahtungsmaterial** | 1 Set | **Bestellt** | 0,75-mm²-Litze (18 AWG), je 10 m schwarz/rot, bestellt. Noch benötigt: Wago 221, Litze 1,5 mm² (230 V), Aderendhülsen | Amazon.de / Elektrohandel |

## 6. Brauzubehör (für einen kompletten Brautag)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 39 | **Lfhelper Edelstahl-Tauchwürzekühler** | 1 Stk. | **Bestellt** | Kühlspirale Ø 23 cm mit 2 × 2 m Silikonschlauch und Verbindungsstücken | Amazon.de |
| 40 | **Hopfensack / Hopfenspinne** | 1 Stk. | Optional | Verhindert Verstopfen von Auslauf und Pumpe | Braushop |
| 41 | **Isoliermantel** für den Kessel | 1 Stk. | Optional | Stabilere Rasten, weniger Heizleistung | Braushop / Eigenbau |
| 42 | **Haken / Flaschenzug** zum Sackziehen | 1 Stk. | Optional | Nasser Sack ≈ 10–15 kg, zum Abtropfen aufhängen | Baumarkt |
| 44 | **Möbelrollen mit Bremse** | 1 Set | **Bestellt** | 4 Stück, Ø 50 mm: 2 mit Bremsen und 2 ohne, Belastbarkeit bis 400 kg gesamt, inkl. Befestigungszubehör; Verwendung für mobile Basis nur nach Tragfähigkeits- und Stabilitätsprüfung | Amazon.de |

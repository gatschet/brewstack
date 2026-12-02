# Bill of Materials (BOM) – v2.19

**Projekt:** `brewstack` (K-RIMS & BIAB Brauanlage auf Basis ProfiCook PC-EKA 1283)  
**Stand:** 02.12.2026  
**Referenz:** Schaltpläne in `hardware/schematics/`, Architektur in `docs/systemarchitektur_funktionsbeschreibung_brewstack.md`

**Status:** Fixiert = entschieden · **Offen** = Produkt noch wählen · Prüfen = vor Bestellung verifizieren · Zurückgestellt = erst nach Test bestellen · Optional

---

## 1. Braukessel & BIAB-Filterung

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 1 | **ProfiCook PC-EKA 1283** Einkochautomat | 1 Stk. | Fixiert | 2100 W (Händlerangabe), 32 L (Ø 37 × 30 cm), analoger Thermostat 30–100 °C, bestehende 18-mm-Bohrung. **Timer laut Produkttitel vorhanden.** *Prüfen: Timer mechanisch oder elektronisch, Dauerstellung? Kocht auf Max. durch? Stecker (amazon.de → vermutlich Schuko)?* | [Amazon.de](https://www.amazon.de/dp/B0DJBLPXX6) |
| 2 | **The Brew Bag 35 L** Maischesack | 1 Stk. | Fixiert | Ø 36 × 43 cm, 100 % Polyester, außenliegende Nähte, PP-Tragegurte | [Amazon.de](https://www.amazon.de/gp/product/B01MUONY4X/ref=sw_img_1?smid=&psc=1) |
| 3 | **Einlegerost / Abstandsgitter** (im Lieferumfang PC-EKA 1283) | 1 Stk. (inkl.) | Fixiert | Bereits beim Einkochautomat enthalten; nach Auspacken prüfen: Material hitzefest, keine scharfen Drahtenden (Schutz Maischesack), Höhe über Auslauf | Im Lieferumfang Pos. 1 |


## 2. Kessel-Auslaufhahn (3/8" für 18-mm-Bohrung ohne Bohren)

> ⏸️ **Pos. 4–8 zurückgestellt – erst nach dem Test mit dem Originalhahn bestellen** (Durchfluss mit Schwerkraft ≥ 3–4 L/min, Lochhöhe, Wandstärke messen). Geplante Variante: Schottverschraubung + Kugelhahn. Alle Gewinde **BSP/G, nicht NPT**.

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 4 | **3/8" Edelstahl-Schottverschraubung** (Weldless Bulkhead) | 1 Stk. | Zurückgestellt | 3/8" AG (Ø 16,7 mm) mit langem Gewinde (≥ 15 mm) inkl. Kontermutter – passt ohne Bohren ins 18-mm-Loch | Braushop / Amazon.de |
| 5 | **TopHomer Mini-Kugelhahn 3/8" IG × AG** | 1 Stk. | Zurückgestellt | SUS304, PN63, bis 120 °C; freier Durchgang ≥ 8 mm prüfen. Alternative: 3/8" IG × IG mit vollem Durchgang | [Amazon.de](https://www.amazon.de/gp/product/B0F6SZRQ38/ref=sw_img_1?smid=&th=1) |
| 6 | **QUARKZMAN Sechskant-Kontermutter 3/8" IG** | 1 Pack | Zurückgestellt | 304 Edelstahl (DN10, 5er-Pack), Gegenmuttern innen/außen | [Amazon.de](https://www.amazon.de/gp/product/B0D9QHPZBD/ref=ewc_pr_img_3?smid=A1O6DRQQGB6QVP&th=1) |
| 7 | **Silikon-Flachdichtungen / O-Ringe (Ø 17 × 27 × 2 mm)** | 2 Stk. | Zurückgestellt | Lebensmittelechtes VMQ-Silikon (bis 200 °C), passend über 3/8"-AG (16,7 mm) & 18-mm-Loch | Amazon.de / Dichtungshandel |
| 8 | **Edelstahl-Schlauchstutzen 3/8" × Ø 12 mm** | 1 Stk. | Zurückgestellt | ⚠️ **Gewindeart nach freiem Hahnende:** Mini-Hahn IG × AG auf der Schottverschraubung → freies Ende ist **AG** → Tülle mit **3/8" IG** (Überwurf). Nur bei Hahn IG × IG passt Tülle mit AG | [Amazon.de](https://www.amazon.de/gp/product/B0HH96RK23/ref=ewc_pr_img_1?smid=A18DUTCOJ71Q5P&th=1) |
| 9 | **PTFE-Gewindedichtband** (Teflonband) | 1 Rolle | Fixiert | 12 mm breit, für alle 3/8"- und 1/2"-Gewindeverbindungen | Baumarkt / Amazon.de |

## 3. Verrohrung, Pumpe & Zirkulation (K-RIMS)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 10 | **12V DC Umwälzpumpe (18 W, bürstenlos, ohne Stecker)** | 1 Stk. | Fixiert | 12 V DC, 18 W (≈ 1,5 A), 1/2" AG, lebensmittelecht, bis 100 °C (im Listing prüfen); Ansteuerung Ein/Aus über Q1, Durchflussregelung über Pos. 11; nicht selbstansaugend → unterhalb Auslauf | [Amazon.de](https://www.amazon.de/gp/product/B0B2RRWHRK/ref=ox_sc_act_title_15?smid=ALSF128LV91MF&th=1) |
| 11 | **U.S. Solid 1/2" Edelstahl-Kugelhahn** IG × IG | 1 Stk. | Prüfen | Drossel, **direkt auf den Pumpenausgang** geschraubt. ⚠️ U.S. Solid liefert oft **NPT** → BSP/G-Ausführung wählen | Amazon.de |
| 12 | **Edelstahl-Schlauchstutzen 12 mm × 1/2"** | 2 Stk. | Prüfen | **1× mit 1/2" IG / Überwurf** (Pumpeneingang, AG an Pumpe) + **1× mit 1/2" AG** (Ausgang Drosselhahn). Bisher 2× AG → passt nicht auf Pumpen-AG | Amazon.de |
| 13 | **Silikonschlauch** (lebensmittelecht) | 3 m | Fixiert | 12 × 16 mm, bis 200 °C | Amazon.de / Braushop |
| 26 | **Silikonschlauch dickwandig 12 × 18 mm** | 1 m | Optional | Saugseite (Auslauf → Pumpe); kollabiert heiß unter Unterdruck nicht | Amazon.de / Braushop |
| 14 | **Edelstahl-Schlauchschellen** | 6 Stk. | Fixiert | Spannbereich 12–20 mm | Baumarkt / Amazon.de |
| 27a | **Edelstahl-Tauchhülse G 1/2" (30 mm, 2er-Pack)** | 1 Pack | Zurückgestellt | Edelstahl, G 1/2" AG (BSP), Länge 30 mm, Außen-Ø 8 mm, Innen-Ø 6 mm (spielfrei für DS18B20); 2. Hülse Reserve / Kessel | [Amazon.de](https://www.amazon.de/dp/B0CSS98VBT) |
| 27b | **1/2" Edelstahl-T-Stück + 2× Schlauchtülle 12 mm** | 1 Set | Zurückgestellt | 1× T-Stück 1/2" IG (3× BSP/G) + 2× Schlauchtülle 12 mm × 1/2" AG für Rücklauf-Messstelle (Gewinde mit PTFE-Band) | Braushop / Amazon.de |
| 28 | **Edelstahlrohr 304 (Ø 12 × 10 mm, 250 mm)** | 1 Stk. | Fixiert | Rücklauf-Lanze am Ende des 12-mm-Silikonschlauchs (taucht in die Maische ein; Schnittkanten kurz entgraten) | [Amazon.de](https://www.amazon.de/dp/B09ZV1R877) |

## 4. Sensorik & Steuerung (M5Stack)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 15 | **M5Stack CoreS3 SE** (ohne Akku) | 1 Stk. | Fixiert | Art.-Nr. 423872; ESP32-S3, fester Schaltschrank-Einbau ohne LiPo. Pins: Port B (G8/G9), Port C (G17/G18) | Bastelgarage.ch |
| 16 | **M5Stack Proto-Modul** (Basisplatine) | 1 Stk. | Fixiert | Lochraster für Treiberstufen Q1–Q3, Pull-Up 4,7 kΩ, Pulldowns (→ `treiber_12v.py`) | Bastelgarage.ch |
| 17 | **M5Stack DIN-Rail Base** | 1 Stk. | Optional | Hutschienen-Halterung. *Prüfen: hat sie einen 12-V-Eingang mit eigenem Wandler? → dann entfällt Pos. 30* | Bastelgarage.ch |
| 18 | **DS18B20 Temperaturfühler** (wasserdicht) | 1–2 Stk. | Fixiert | Edelstahlhülse, **Silikon-/PTFE-Kabel** (nicht PVC); optional 2. Fühler (Kessel) zur Plausibilisierung | Amazon.de / Elektronik |
| 19 | **Solid State Relais** + Kühlkörper | 1 Stk. | Prüfen | Nullspannungsschaltend, ≥ 25 A, 3–32 V DC Eingang. **Markenware** (Crydom, Carlo Gavazzi, Celduc) statt Fotek-Kopie; ≈ 11–15 W Verlust → Kühlkörper **außen** | Elektronikhandel |
| 20 | **12V DC Hutschienen-Netzteil 5 A** | 1 Stk. | Fixiert | z. B. Mean Well HDR-60-12 (60 W, SELV) – Pumpe + K1 + Controller | Elektronikhandel |
| 29 | **K1 Freigabe-Relais** 12 V DC Spule, 1 Schliesser 16 A AC1 | 1 Stk. | **Offen** | In Serie zum SSR (SSR fällt leitend aus); z. B. Finder 40.31 + Hutschienensockel oder Hutschienen-Koppelrelais 16 A | Elektronikhandel |
| 30 | **DC/DC-Wandler 12 → 5 V, ≥ 2 A** | 1 Stk. | **Offen** | Versorgung CoreS3 über M-Bus 5 V (entfällt ggf. mit Pos. 17) | Elektronikhandel |
| 31 | **MOSFET IRLB8721** (TO-220, Logic-Level) | 3 Stk. | Fixiert | Q1 Pumpe (PWM), Q2 Spule K1, Q3 SSR-Eingang; THT passend für Proto-Modul | Elektronikhandel |
| 32 | **Dioden** | 1 Set | Fixiert | D1 Pumpe: Schottky **1N5822** (3 A, für PWM); D2 Spule K1: 1N4007 | Elektronikhandel |
| 33 | **Widerstände** (Metallfilm, 0,25 W) | 1 Set | Fixiert | 3× 100 Ω (Gate), 3× 10 kΩ (Pulldown), 1× 4,7 kΩ (1-Wire, falls nicht beim Fühler) | Elektronikhandel |

## 5. Schaltschrank & Elektrik

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 21 | **Schaltschrankgehäuse (IP65)** + Hutschiene | 1 Set | Fixiert | Spritzwassergeschützt, 35-mm-DIN-Rail; Ausschnitt/Fenster für CoreS3-Display einplanen | Elektrohandel / Amazon |
| 22 | **230V Einbausteckdose (CH Typ 13, 10A)** + Zuleitung T12 | 1 Set | Fixiert | 2100 W ≈ **9,1 A** → T13 10 A ok; Zuleitung 3 × 1,5 mm² | Elektrohandel CH |
| 23 | **Hauptschalter / Not-Aus-Schalter** | 1 Stk. | **Offen** | 2-polig, 16 A, Schalttafeleinbau (allpolige Trennung L + N) | Elektrohandel / Amazon |
| 34 | **F1 Sicherungshalter + Feinsicherung 5×20 1 A träge** | 1 Set | Fixiert | Hutschienen-Sicherungsklemme, Absicherung Netzteil-Zuleitung | Elektrohandel |
| 35 | **F2 Sicherung 12 V, 5 A** | 1 Set | Fixiert | Hutschienen-Sicherungsklemme 5×20 oder Kfz-Flachsicherungshalter | Elektrohandel |
| 36 | **Kabelverschraubungen** M20 / M16 (IP68) | 1 Set | Fixiert | Zugentlastung Netzzuleitung + Sensor-/Pumpenkabel falls nicht über GX | Elektrohandel |
| 37 | **PE-Klemme / Schutzleiterschiene** | 1 Stk. | Fixiert | Hutschienen-Schutzleiterklemme; PE zu Dose, Netzteil, SSR-Kühlkörper | Elektrohandel |
| 38 | **Wärmeleitpad / -paste** | 1 Stk. | Fixiert | SSR auf Kühlkörper | Elektronikhandel |
| 24 | **GX12 / GX16 Einbau-Steckverbinder** | 1 Set | **Offen** | 1× 3-polig (DS18B20), 1× 2-polig (12V Pumpe) – **nur Kleinspannung** | Amazon.de / Elektronik |
| 25 | **Verdrahtungsmaterial** | 1 Set | **Offen** | Wago 221, Litze 1,5 mm² (230V) & 0,75 mm² (12V), Aderendhülsen | Baumarkt / Handel |

## 6. Brauzubehör (für einen kompletten Brautag)

| Pos. | Komponente | Menge | Status | Spezifikation / Hinweis | Bezugsquelle |
| :--- | :--- | :---: | :--- | :--- | :--- |
| 39 | **Würzekühler** (Edelstahl-Tauchkühler) | 1 Stk. | Optional | Oder bewusst „No-Chill“ im Kanister | Braushop |
| 40 | **Hopfensack / Hopfenspinne** | 1 Stk. | Optional | Verhindert Verstopfen von Auslauf und Pumpe | Braushop |
| 41 | **Isoliermantel** für den Kessel | 1 Stk. | Optional | Stabilere Rasten, weniger Heizleistung | Braushop / Eigenbau |
| 42 | **Haken / Flaschenzug** zum Sackziehen | 1 Stk. | Optional | Nasser Sack ≈ 10–15 kg, zum Abtropfen aufhängen | Baumarkt |

---

## Änderungen v2.18 → v2.19

- Pos. 1, 22: 2100 W / 9,1 A (Händlerangabe) statt 2000 W / 8,7 A
- Pos. 3: Gitter Ø 33–35 cm statt 25–30 cm
- Pos. 4–8: Status „Zurückgestellt“ bis Test mit Originalhahn; Pos. 8 Gewindeart korrigiert (freies Hahnende ist AG)
- Pos. 10: Status Offen – Pumpenmodell noch nicht gewählt
- Pos. 11, 12: NPT-Warnung; Tüllen 1× IG + 1× AG statt 2× AG
- Pos. 19: Markenware ≥ 25 A, Kühlkörper außen
- Pos. 20: aufgeteilt in Netzteil 5 A (20), K1 (29), DC/DC (30), MOSFETs (31), Dioden (32), Widerstände (33)
- Neu: 26–28 (Hydraulik), 34–38 (Elektrik), 39–42 (Brauzubehör)

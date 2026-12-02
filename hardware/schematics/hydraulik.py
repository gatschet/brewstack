"""Rohrleitungsschema 5: Seitenansicht Kessel + K-RIMS-Kreislauf (brewstack).

Massstäbliche Skizze (Masse in cm). Die Parameter unten durch Messwerte
ersetzen; „zu messen“-Werte sind Schätzungen.

Erzeugen:  .venv/bin/python hardware/schematics/hydraulik.py
Ausgabe:   hardware/schematics/hydraulik.svg
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm
from schemdraw.segments import Segment, SegmentCircle, SegmentPoly

OUT = Path(__file__).with_suffix(".svg")

# --- Parameter [cm] ------------------------------------------------------------
D_KESSEL = 37.0        # Innendurchmesser (Datenblatt)
H_KESSEL = 30.0        # Innenhöhe (Datenblatt)
H_AUSLAUF = 4.0        # Mitte 18-mm-Loch über Kesselboden        → ZU MESSEN
D_LOCH = 1.8           # Lochdurchmesser
H_GITTER = 2.5         # Höhe Abstandsgitter                        → offen (2–3 cm)
D_GITTER = 34.0        # Durchmesser Abstandsgitter                 → Ziel 33–35 cm
H_FUELL = 25.0         # Füllstand beim Maischen (Schätzung)
DH_PUMPE = 20.0        # Pumpe (Mitte) unter Auslauf                → Aufstellung
STEIGROHR = False      # Innen Winkel + Steigrohr nach unten (Variante c)

MESSWERTE = {"H_AUSLAUF", "H_GITTER"}  # werden als „zu messen“ markiert

S = 0.25  # Zeichnungseinheiten pro cm
C_WALL, C_PIPE, C_BAG = "#37474f", "#455a64", "#ef6c00"
C_LIQ, C_MALT, C_HEAT, C_WARN = "#e3f2fd", "#efebe9", "#c62828", "#c62828"


def P(x, y):
    return (x * S, y * S)


class Skizze(elm.Element):
    """Freie Zeichnung in absoluten cm-Koordinaten."""

    def line(self, *pts, **st):
        st.setdefault("lw", 2)
        self.segments.append(Segment([P(*p) for p in pts], **st))

    def poly(self, pts, **st):
        self.segments.append(SegmentPoly([P(*p) for p in pts], **st))

    def circle(self, c, r, **st):
        self.segments.append(SegmentCircle(P(*c), r * S, **st))

    # ISO 10628: Absperrarmatur (Kugelhahn) als „Fliege“
    def ventil(self, c, vertikal=False, w=2.4, h=1.6):
        x, y = c
        if vertikal:
            a = [(x - h / 2, y - w / 2), (x + h / 2, y - w / 2), (x, y)]
            b = [(x - h / 2, y + w / 2), (x + h / 2, y + w / 2), (x, y)]
        else:
            a = [(x - w / 2, y - h / 2), (x - w / 2, y + h / 2), (x, y)]
            b = [(x + w / 2, y - h / 2), (x + w / 2, y + h / 2), (x, y)]
        self.poly(a, fill="white", color=C_PIPE, lw=1.5, zorder=3)
        self.poly(b, fill="white", color=C_PIPE, lw=1.5, zorder=3)

    # Pumpe: Kreis mit Dreieck in Förderrichtung (nach rechts)
    def pumpe(self, c, r=2.6):
        x, y = c
        self.circle(c, r, fill="white", color=C_PIPE, lw=1.8, zorder=3)
        self.poly([(x - r * 0.45, y + r * 0.6), (x - r * 0.45, y - r * 0.6), (x + r * 0.75, y)],
                  fill=C_PIPE, color=C_PIPE, zorder=4)

    # Messstelle (Instrumentenkreis)
    def messstelle(self, c, r=1.9):
        self.circle(c, r, fill="white", color=C_PIPE, lw=1.5, zorder=3)

    def mass(self, x, y1, y2):
        """Vertikale Masslinie mit Pfeilen an x zwischen y1 und y2."""
        self.line((x, y1), (x, y2), lw=1, color="#616161", arrow="<->", arrowwidth=0.12, arrowlength=0.2)
        self.line((x - 1, y1), (x + 1, y1), lw=0.8, color="#9e9e9e")
        self.line((x - 1, y2), (x + 1, y2), lw=0.8, color="#9e9e9e")


def zahl(v):
    return f"{v:g}".replace(".", ",")


def label(d, x, y, text, **kw):
    kw.setdefault("fontsize", 10)
    d += elm.Label().at(P(x, y)).label(text, **kw)


with schemdraw.Drawing(file=str(OUT), show=False) as d:
    d.config(fontsize=10)
    k = Skizze().at((0, 0)).theta(0)
    W, H = D_KESSEL, H_KESSEL
    y_pumpe = H_AUSLAUF - DH_PUMPE
    x_ein = W + 8          # senkrechter Saugschlauch
    x_pumpe = W + 13
    x_steig = W + 21       # senkrechte Druckleitung
    x_rueck = W - 4        # Rücklauf-Auslass im Kessel
    y_ueber = H + 5        # Leitung über den Rand

    # Flüssigkeit, Malzbett, Gitter
    k.poly([(0, 0), (W, 0), (W, H_FUELL), (0, H_FUELL)], fill=C_LIQ, color=C_LIQ, lw=0, zorder=0)
    g0 = (W - D_GITTER) / 2
    k.poly([(0.6, H_GITTER), (W - 0.6, H_GITTER), (W - 0.6, H_FUELL - 3), (0.6, H_FUELL - 3)],
           fill=C_MALT, color=C_MALT, lw=0, zorder=1)
    k.poly([(g0, 0), (g0 + D_GITTER, 0), (g0 + D_GITTER, H_GITTER), (g0, H_GITTER)],
           fill="none", color="#78909c", lw=1.2, ls=":", zorder=2)
    for i in range(1, 12):
        xi = g0 + i * D_GITTER / 12
        k.line((xi, 0), (xi, H_GITTER), lw=0.6, color="#b0bec5", zorder=2)
    # Füllstand-Marke
    k.line((1, H_FUELL), (W - 1, H_FUELL), lw=1, color="#1565c0", ls="--", zorder=2)
    k.poly([(W - 7, H_FUELL + 1.4), (W - 5, H_FUELL + 1.4), (W - 6, H_FUELL)], fill="#1565c0", color="#1565c0", zorder=2)

    # Brew Bag (über den Rand geschlagen)
    k.line((-1.4, H - 6), (-1.4, H + 0.8), (0.6, H + 0.8), (0.6, H_GITTER), (W - 0.6, H_GITTER),
           (W - 0.6, H + 0.8), (W + 1.4, H + 0.8), (W + 1.4, H - 6), lw=1.6, color=C_BAG, ls="--", zorder=2)

    # Kessel: Wand, Boden, Heizzone, Tisch
    k.line((0, H), (0, 0), (W, 0), (W, H), lw=3.5, color=C_WALL, zorder=5)
    k.poly([(0, -3), (W, -3), (W, 0), (0, 0)], fill="#ffebee", color=C_HEAT, lw=1, zorder=1)
    k.line((-12, -3), (W + 4, -3), lw=1.5, color="#8d6e63")

    # Auslauf + Kugelhahn
    k.line((W - 1.2, H_AUSLAUF - D_LOCH / 2), (W - 1.2, H_AUSLAUF + D_LOCH / 2), lw=4, color=C_PIPE, zorder=6)
    if STEIGROHR:
        k.line((W, H_AUSLAUF), (W - 2.5, H_AUSLAUF), (W - 2.5, 0.8), lw=2.5, color=C_PIPE, zorder=6)
    k.line((W, H_AUSLAUF), (x_ein, H_AUSLAUF), lw=2.5, color=C_PIPE, zorder=2)
    k.ventil((W + 4, H_AUSLAUF))

    # Saugleitung -> Pumpe -> Drossel -> Messstelle -> Rücklauf
    k.line((x_ein, H_AUSLAUF), (x_ein, y_pumpe), (x_pumpe - 2.6, y_pumpe), lw=2.5, color=C_PIPE, zorder=2)
    k.line((x_ein, H_AUSLAUF - 6), (x_ein, H_AUSLAUF - 9), lw=2.5, color=C_PIPE, arrow="->",
           arrowwidth=0.3, arrowlength=0.35, zorder=2)
    k.pumpe((x_pumpe, y_pumpe))
    k.line((x_pumpe + 2.6, y_pumpe), (x_steig, y_pumpe), (x_steig, y_ueber), (x_rueck, y_ueber),
           (x_rueck, H_FUELL - 4), lw=2.5, color=C_PIPE, zorder=2)
    k.line((x_rueck, H_FUELL + 2), (x_rueck, H_FUELL - 4), lw=2.5, color=C_PIPE, arrow="->",
           arrowwidth=0.3, arrowlength=0.35, zorder=2)
    k.ventil((x_steig, y_pumpe + 7), vertikal=True)
    y_t = H_AUSLAUF + 8
    k.line((x_steig, y_t), (x_steig + 4, y_t), lw=1.5, color=C_PIPE, zorder=2)
    k.messstelle((x_steig + 5.9, y_t))
    k.line((x_steig, y_t + 9), (x_steig, y_t + 12), lw=2.5, color=C_PIPE, arrow="->",
           arrowwidth=0.3, arrowlength=0.35, zorder=2)

    # Masslinien
    k.mass(-5, 0, H_GITTER)
    k.mass(-9, 0, H_AUSLAUF)
    k.mass(-13, 0, H_FUELL)
    k.mass(x_steig + 12, y_pumpe, H_AUSLAUF)
    d += k

    # --- Beschriftungen ----------------------------------------------------------
    def wert(name, v):
        return f"{zahl(v)} cm" + (" (zu messen)" if name in MESSWERTE else "")

    # Masstexte links neben der äussersten Masslinie, mit Hilfslinie zur Höhe
    for y_txt, y_ref, x_mass, txt in [
        (H_FUELL / 2, H_FUELL / 2, -13, f"Füllstand ≈ {zahl(H_FUELL)} cm"),
        (H_AUSLAUF + 3, H_AUSLAUF, -9, f"Auslauf: {wert('H_AUSLAUF', H_AUSLAUF)}"),
        (-2.5, H_GITTER / 2, -5, f"Gitter: {wert('H_GITTER', H_GITTER)}"),
    ]:
        d += elm.Line().at(P(-15, y_txt)).to(P(x_mass, y_ref)).color("#bdbdbd").linewidth(0.6)
        label(d, -15.5, y_txt, txt, halign="right")
    label(d, x_steig + 13, (y_pumpe + H_AUSLAUF) / 2,
          f"ΔH = {zahl(DH_PUMPE)} cm\nPumpe tiefer als Auslauf\n(nicht selbstansaugend)", halign="left")

    label(d, -40, H + 10, f"5  Rohrleitungsschema – Seitenansicht  (Kessel Ø {zahl(D_KESSEL)} × {zahl(H_KESSEL)} cm, Masse in cm)",
          fontsize=12, halign="left")
    label(d, W / 2, (H_GITTER + H_FUELL - 3) / 2, "Brew Bag 35 L\nmit Malzschüttung", color="#5d4037")
    label(d, W / 2, H_GITTER + 1.2, f"Abstandsgitter Ø {zahl(D_GITTER)} cm", color="#546e7a", fontsize=9)
    label(d, W / 2, -1.5, "Heizung unter dem Boden, 2100 W", color=C_HEAT, fontsize=9)
    label(d, W - 6, H_FUELL + 2.4, "Füllstand", color="#1565c0", fontsize=9)
    label(d, -2.8, H - 3, "Beutel über\nden Rand", color=C_BAG, fontsize=9, halign="right")
    label(d, W + 4, H_AUSLAUF + 2.4, "V1 Auslauf\n3/8″", fontsize=9)
    label(d, x_pumpe, y_pumpe - 4.6, "P1 Pumpe 12 V\n1/2″", fontsize=9)
    label(d, x_steig - 1.6, y_pumpe + 7, "V2 Drossel\n1/2″", fontsize=9, halign="right")
    label(d, x_steig + 5.9, y_t, "TT\nT1", fontsize=8)
    label(d, x_steig + 8.3, y_t, "T-Stück +\nTauchhülse\nDS18B20", fontsize=9, halign="left")
    label(d, x_ein - 0.8, H_AUSLAUF - 12, "Saugseite\nSilikon 12×18", fontsize=9, halign="right")
    label(d, x_steig + 0.8, y_ueber - 4, "Druckseite\n12×16", fontsize=9, halign="left")
    label(d, x_rueck - 1, H_FUELL - 5.5, "Rücklauf unter\nFlüssigkeitsspiegel", fontsize=9, halign="right")

    # --- Plausibilitätsprüfung ---------------------------------------------------
    hinweise = []
    if not STEIGROHR and H_AUSLAUF + D_LOCH / 2 > H_GITTER:
        hinweise.append(f"Achtung: Auslauf-Oberkante ({zahl(H_AUSLAUF + D_LOCH / 2)} cm) liegt über Gitter-Oberkante "
                        f"({zahl(H_GITTER)} cm): Beutel kann sich ansaugen → höheres Gitter oder Steigrohr nach unten.")
    if DH_PUMPE <= 0:
        hinweise.append("Achtung: Pumpe liegt nicht tiefer als der Auslauf → läuft nicht selbstständig voll.")
    if D_GITTER < 33:
        hinweise.append(f"Achtung: Gitter Ø {zahl(D_GITTER)} cm: Beutel liegt am Rand auf dem beheizten Boden.")
    for i, h in enumerate(hinweise):
        label(d, -40, y_pumpe - 9 - i * 2.6, h, color=C_WARN, halign="left")

print(f"geschrieben: {OUT}")

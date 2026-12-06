"""Schaltplan 6.2: 12-V-Treiberstufen + DS18B20 (brewstack).

Erzeugen:  .venv/bin/python hardware/schematics/treiber_12v.py
Ausgabe:   hardware/schematics/treiber_12v.svg
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

OUT = Path(__file__).with_suffix(".svg")

TOP, GND12_Y, GND5_Y = 10.0, 0.0, -5.0


def treiber(d, x, last, name_last, diode_name, q, gpio):
    """Low-Side-Kanal mit Optokoppler-/MOSFET-Schaltmodul und Freilaufdiode."""
    d += elm.Dot().at((x, TOP))
    d += last.at((x, TOP)).down().length(3).label(name_last, loc="top")
    d += elm.Dot()
    load_bottom = d.here
    if diode_name:
        d += elm.Line().right(1.8)
        d += elm.Diode().up().toy(TOP).label(diode_name, loc="bottom", ofst=0.15)
        d += elm.Dot()
    box_left, box_right = x - 1.5, x + 1.5
    box_top, box_bottom = 6.0, 3.0
    d += elm.Line().at(load_bottom).toy(box_top)
    d += elm.Line().at((box_left, box_top)).tox(box_right)
    d += elm.Line().at((box_right, box_top)).toy(box_bottom)
    d += elm.Line().at((box_right, box_bottom)).tox(box_left)
    d += elm.Line().at((box_left, box_bottom)).toy(box_top)
    d += elm.Label().at((x, 4.7)).label(f"{q}\nSchaltmodul", halign="center", fontsize=10)
    d += elm.Label().at((box_left - 0.2, 5.0)).label("SIG+", loc="left", fontsize=9)
    d += elm.Label().at((box_left - 0.2, 3.8)).label("SIG−", loc="left", fontsize=9)
    d += elm.Dot().at((box_left, 5.0))
    d += elm.Dot().at((box_left, 3.8))
    d += elm.Dot().at((x, box_top))
    d += elm.Dot().at((x, box_bottom))
    d += elm.Line().at((x, box_bottom)).down(1.0)
    d += elm.Ground().label("0 V-12", loc="right", fontsize=9)
    d += elm.Line().at((box_left, 5.0)).left(2.2)
    d += elm.Tag(width=2.6).left().label(gpio, fontsize=11)
    d += elm.Line().at((box_left, 3.8)).left(0.8)
    d += elm.Tag(width=3.8).left().label("M5 GND · Pin 1/3/5", fontsize=8)


with schemdraw.Drawing(file=str(OUT), show=False) as d:
    d.config(fontsize=11, unit=2.5)

    # Einspeisung + Schienen
    d += elm.Line().at((-6, TOP)).right(0.5).label("+12 V\nHDR-30-12 (G1)", loc="left")
    d += elm.Fuse().right(3).label("F2  2 A")
    d += elm.Line().tox(26)
    d += elm.Label().at((26.3, TOP)).label("+12 V", halign="left")
    # Kanäle
    treiber(d, 3,  elm.Motor(),     "M1\nPumpe 12 V",       "D1",  "Q1", "G9 Ein/Aus · Pin 10")
    treiber(d, 21, elm.LED(),       "SSR1\nEingang 3–32 V", None,  "Q3", "G8 Heizen · Pin 4")

    # DS18B20 mit Pull-up (3,3 V vom M5Stack)
    x = 31
    m5_left, m5_right = 28.8, 34.8
    m5_top, m5_bottom = 13.0, 10.2
    d += elm.Line().at((m5_left, m5_top)).tox(m5_right)
    d += elm.Line().at((m5_right, m5_top)).toy(m5_bottom)
    d += elm.Line().at((m5_right, m5_bottom)).tox(m5_left)
    d += elm.Line().at((m5_left, m5_bottom)).toy(m5_top)
    d += elm.Label().at(((m5_left + m5_right) / 2, 11.8)).label(
        "CoreS3 SE\nAXP2101", halign="center", fontsize=10)
    d += elm.Line().at((m5_left, 12.3)).left(2.0)
    d += elm.Tag(width=4.2).left().label("+5 V · G2 / M5-Bus Pin 28", fontsize=9)
    d += elm.Line().at((m5_left, 11.0)).left(2.0)
    d += elm.Tag(width=4.2).left().label("0 V-5 / M5 GND Pin 1/3/5", fontsize=9)
    sensor_vdd_y = 8.0
    d += elm.Line().at((x, m5_bottom)).toy(sensor_vdd_y)
    d += elm.Dot()
    d += elm.Label().at((x + 0.2, sensor_vdd_y + 0.2)).label("3,3 V · M5-Bus Pin 12", fontsize=9)
    d += elm.Resistor().down().length(3).label("4,7 kΩ", loc="bottom")
    d += elm.Dot()
    dq = d.here
    d += elm.Line().left(2.5)
    d += elm.Tag(width=3.2).left().label("G18 1-Wire · Pin 15", fontsize=10)
    sensor = elm.Ic(pins=[elm.IcPin(name="GND", side="left", anchorname="gnd"),
                          elm.IcPin(name="DQ", side="left", anchorname="dq"),
                          elm.IcPin(name="VDD", side="left", anchorname="vdd")],
                    edgepadW=0.8, pinspacing=1.2, label="DS18B20\nT1 / T2").anchor("dq").at((dq[0] + 3, dq[1]))
    d += elm.Line().at(dq).right(3)
    d += sensor
    d += elm.Line().at(sensor.vdd).left(1.5)
    d += elm.Line().toy(sensor_vdd_y)
    d += elm.Line().tox(x)
    d += elm.Line().at(sensor.gnd).left(1.5)
    d += elm.Line().down(0.8)
    d += elm.Ground().label("M5 GND · Pin 1/3/5", loc="right", fontsize=9)

    d += elm.Label().at((-6, -2.5)).label(
        "Q1 und Q3: Youmile Optokoppler-/MOSFET-Schaltmodule, DC 5–36 V. "
        "D1: Schottky 1N5822. Q2/G17 für eine spätere K1-Nachrüstung reserviert. "
        "M5Stack CoreS3 SE: Port B = G8/G9, Port C = G17/G18. "
        "5 V an M5-Bus Pin 28 nur mit BUS_OUT_EN = LOW; kein gleichzeitiges USB-C.\n"
        "SIG+ und SIG− liegen auf der 5-V-Controllerseite; Lastanschlüsse und 0 V-12 auf der getrennten 12-V-Seite.\n"
        "3,3-V-Eingangspegel, Eingangsstrom und sicheren Aus-Zustand vor Anschluss prüfen.\n"
        "Pumpe nur Ein/Aus; Durchfluss mechanisch über Kugelventil auf der Druckseite.",
        halign="left", valign="top", fontsize=10)
print(f"geschrieben: {OUT}")

"""Schaltplan 6.2: 12-V-Treiberstufen + DS18B20 (brewstack).

Erzeugen:  .venv/bin/python hardware/schematics/treiber_12v.py
Ausgabe:   hardware/schematics/treiber_12v.svg
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

OUT = Path(__file__).with_suffix(".svg")

TOP, GND_Y = 10.0, 0.0       # +12-V-Schiene / GND-Schiene


def treiber(d, x, last, name_last, diode_name, q, gpio):
    """Ein Low-Side-Kanal: Last an +12 V, N-MOSFET nach GND, Freilaufdiode, Gate-R + Pulldown."""
    d += elm.Dot().at((x, TOP))
    d += last.at((x, TOP)).down().length(3).label(name_last, loc="top")
    d += elm.Dot()
    load_bottom = d.here
    if diode_name:
        d += elm.Line().right(1.8)
        d += elm.Diode().up().toy(TOP).label(diode_name, loc="bottom", ofst=0.15)
        d += elm.Dot()
    d += elm.Line().at(load_bottom).down(0.5)
    fet = elm.NFet().right().reverse().anchor("drain")
    d += fet
    d += elm.Label().at((x + 0.5, fet.source[1] + 0.3)).label(q, halign="left")
    d += elm.Line().at(fet.source).toy(GND_Y)
    d += elm.Dot()
    # Gate
    d += elm.Line().at(fet.gate).left(0.6)
    d += elm.Dot()
    gate_node = d.here
    d += elm.Resistor().left(2.2).label("100 Ω")
    d += elm.Tag(width=2.6).left().label(gpio, fontsize=11)
    d += elm.Resistor().at(gate_node).down().toy(GND_Y).label("10 kΩ", loc="bottom")
    d += elm.Dot()


with schemdraw.Drawing(file=str(OUT), show=False) as d:
    d.config(fontsize=11, unit=2.5)

    # Einspeisung + Schienen
    d += elm.Line().at((-6, TOP)).right(0.5).label("+12 V\nNetzteil G1", loc="left")
    d += elm.Fuse().right(3).label("F2  5 A")
    d += elm.Line().tox(26)
    d += elm.Label().at((26.3, TOP)).label("+12 V", halign="left")
    d += elm.Line().at((-6, GND_Y)).tox(26)
    d += elm.Label().at((26.3, GND_Y)).label("GND", halign="left")
    d += elm.Ground().at((-6, GND_Y))

    # Kanäle
    treiber(d, 3,  elm.Motor(),     "M1\nPumpe 12 V",       "D1",  "Q1", "G9 PWM")
    treiber(d, 12, elm.Inductor2(), "K1\nSpule 12 V",       "D2",  "Q2", "G17 Freigabe")
    treiber(d, 21, elm.LED(),       "SSR1\nEingang 3–32 V", None,  "Q3", "G8 Heizen")

    # DS18B20 mit Pull-up (3,3 V vom M5Stack)
    x = 31
    d += elm.Vdd().at((x, TOP)).label("3,3 V (CoreS3)")
    d += elm.Resistor().down().length(3).label("4,7 kΩ", loc="bottom")
    d += elm.Dot()
    dq = d.here
    d += elm.Line().left(2.5)
    d += elm.Tag(width=2.6).left().label("G18 1-Wire", fontsize=11)
    sensor = elm.Ic(pins=[elm.IcPin(name="GND", side="left", anchorname="gnd"),
                          elm.IcPin(name="DQ", side="left", anchorname="dq"),
                          elm.IcPin(name="VDD", side="left", anchorname="vdd")],
                    edgepadW=0.8, pinspacing=1.2, label="DS18B20\nT1 / T2").anchor("dq").at((dq[0] + 3, dq[1]))
    d += elm.Line().at(dq).right(3)
    d += sensor
    d += elm.Line().at(sensor.vdd).left(1.5)
    d += elm.Line().toy(TOP)
    d += elm.Line().tox(x)
    d += elm.Line().at(sensor.gnd).left(1.5)
    d += elm.Line().toy(GND_Y)
    d += elm.Ground()

    d += elm.Label().at((-6, -1.8)).label(
        "Q1–Q3: IRLB8721 (TO-220, Logic-Level, Vgs(th) 1,35–2,35 V).   "
        "D1: Schottky 1N5822 (PWM-tauglich), D2: 1N4007.   M5Stack CoreS3 SE: Port B = G8/G9, Port C = G17/G18.\n"
        "Alle Gates mit 10-kΩ-Pulldown → Ausgänge beim Booten AUS.",
        halign="left", valign="top", fontsize=10)
print(f"geschrieben: {OUT}")

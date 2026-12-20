"""Schaltplan 6.2: 12-V-Treiberstufen + DS18B20 (brewstack).

Erzeugen:  .venv/bin/python hardware/schematics/treiber_12v.py
Ausgabe:   hardware/schematics/treiber_12v.svg
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

OUT = Path(__file__).with_suffix(".svg")

TOP, GND12_Y, GND5_Y = 10.0, 0.0, -5.0


def treiber(d, x, last, name_last, diode_name, q, gpio, pulldown=False):
    """High-Side-Kanal: Schaltmodul schaltet +12 V nach OUT+, OUT− ist intern mit DC− verbunden."""
    box_left, box_right = x - 1.7, x + 1.7
    box_top, box_bottom, gy = 9.0, 6.0, 1.0
    dcm_x, outm_x, outp_x = x - 1.2, x - 0.3, x + 1.0

    d += elm.Dot().at((x, TOP))
    d += elm.Line().at((x, TOP)).toy(box_top)
    d += elm.Line().at((box_left, box_top)).tox(box_right)
    d += elm.Line().at((box_right, box_top)).toy(box_bottom)
    d += elm.Line().at((box_right, box_bottom)).tox(box_left)
    d += elm.Line().at((box_left, box_bottom)).toy(box_top)
    d += elm.Label().at((x + 0.4, 7.5)).label(f"{q}\nSchaltmodul", halign="center", fontsize=10)
    d += elm.Label().at((x + 0.15, box_top - 0.3)).label("DC+", halign="left", fontsize=8)
    for tx, name in ((dcm_x, "DC−"), (outm_x, "OUT−"), (outp_x, "OUT+")):
        d += elm.Dot().at((tx, box_bottom))
        d += elm.Label().at((tx, box_bottom + 0.3)).label(name, halign="center", fontsize=8)
    d += elm.Dot().at((x, box_top))

    # Last zwischen OUT+ und 0 V-12
    d += elm.Line().at((outp_x, box_bottom)).down(0.8)
    lt = d.here
    if last == "SSR":
        sl, sr, st, sb = outp_x - 1.2, outp_x + 1.2, lt[1], lt[1] - 1.8
        d += elm.Line().at((sl, st)).tox(sr)
        d += elm.Line().at((sr, st)).toy(sb)
        d += elm.Line().at((sr, sb)).tox(sl)
        d += elm.Line().at((sl, sb)).toy(st)
        d += elm.Label().at((outp_x, (st + sb) / 2)).label("SSR1\nHeizung", halign="center", fontsize=10)
        d += elm.Label().at((sr + 0.2, st - 0.3)).label("3 (+)", halign="left", fontsize=9)
        d += elm.Label().at((sr + 0.2, sb + 0.3)).label("4 (−)", halign="left", fontsize=9)
        d += elm.Line().at((outp_x, sb)).toy(gy)
    else:
        d += last.at(lt).down().toy(2.2)
        d += elm.Label().at((x + 4.5, 3.5)).label(name_last, halign="left", fontsize=10)
        d += elm.Line().toy(gy)
    d += elm.Dot()
    if diode_name:
        d += elm.Dot().at(lt)
        d += elm.Line().at(lt).right(1.8)
        dx = d.here[0]
        d += elm.Diode().at((dx, gy)).up().toy(lt[1]).label(diode_name, loc="bottom", ofst=0.15)
        d += elm.Dot()
        d += elm.Line().at((outp_x, gy)).tox(dx)

    # DC− und OUT− auf 0 V-12
    d += elm.Line().at((dcm_x, box_bottom)).toy(gy)
    d += elm.Line().at((outm_x, box_bottom)).toy(gy)
    d += elm.Line().at((dcm_x, gy)).tox(outp_x)
    d += elm.Dot().at((outm_x, gy))
    d += elm.Line().at((outm_x, gy)).down(0.5)
    d += elm.Ground().label("0 V-12", loc="right", fontsize=9)

    # Steuerseite
    d += elm.Dot().at((box_left, 8.0))
    d += elm.Dot().at((box_left, 6.8))
    d += elm.Label().at((box_left + 0.25, 8.0)).label("SIG+", halign="left", fontsize=9)
    d += elm.Label().at((box_left + 0.25, 6.8)).label("SIG−", halign="left", fontsize=9)
    d += elm.Line().at((box_left, 8.0)).left(3.0)
    d += elm.Tag(width=4.2).left().label(gpio, fontsize=9)
    d += elm.Line().at((box_left, 6.8)).left(3.0)
    d += elm.Tag(width=4.2).left().label("M5 GND · Pin 1/3/5", fontsize=9)
    if pulldown:
        d += elm.Resistor().at((box_left - 1.2, 8.0)).down().length(1.2).label("10 kΩ", loc="right", fontsize=8)


with schemdraw.Drawing(file=str(OUT), show=False) as d:
    d.config(fontsize=11, unit=2.5)

    # Einspeisung + Schienen
    d += elm.Line().at((-6, TOP)).right(0.5).label("+12 V\nHDR-30-12 (G1)", loc="left")
    d += elm.Fuse().right(3).label("F2  2 A")
    d += elm.Line().tox(26)
    d += elm.Label().at((26.3, TOP)).label("+12 V", halign="left")
    # Kanäle
    treiber(d, 3,  elm.Motor(),     "M1\nPumpe 12 V",       "D1",  "Q1", "G9 Ein/Aus · Pin 10", pulldown=True)
    treiber(d, 21, "SSR",           None,                   None,  "Q3", "G8 Heizen · Pin 4", pulldown=True)

    d += elm.Label().at((3, 13.2)).label("Kanal 1: Pumpe (Q1 schaltet M1)", halign="center", fontsize=11)
    d += elm.Label().at((21, 13.2)).label("Kanal 2: Heizung (Q3 schaltet SSR1)", halign="center", fontsize=11)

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
    d += elm.Label().at((x - 0.2, sensor_vdd_y + 0.3)).label("3,3 V · M5-Bus Pin 12", halign="right", fontsize=9)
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

    d += elm.Label().at((34, 1.5)).label("DS18B20: direkt am GPIO (3,3 V), kein Treiber", halign="center", fontsize=10)
    d += elm.Label().at((-6, -2.5)).label(
        "Q1 und Q3: Youmile Optokoppler-/MOSFET-Schaltmodule, DC 5–36 V. "
        "D1: Schottky 1N5822. Q2/G17 für eine spätere K1-Nachrüstung reserviert. "
        "M5Stack CoreS3 SE: Port B = G8/G9, Port C = G17/G18. "
        "5 V an M5-Bus Pin 28 nur mit BUS_OUT_EN = LOW; kein gleichzeitiges USB-C.\n"
        "Die Module sind High-Side-Schalter: DC+ = +12 V, OUT+ = geschaltetes +12 V zur Last, OUT− ist im Modul mit DC− verbunden (0 V-12).\n"
        "SIG+ und SIG− liegen auf der 5-V-Controllerseite; Lastanschlüsse und 0 V-12 auf der getrennten 12-V-Seite.\n"
        "3,3-V-Eingangspegel, Eingangsstrom und sicheren Aus-Zustand vor Anschluss prüfen.\n"
        "Q1/Q3: 10-kΩ-Pull-Down SIG+ → SIG− hält Pumpe und SSR beim Booten aus; Heizung per Slow-PWM (Periode 1–2 s).\n"
        "Pumpe nur Ein/Aus; Durchfluss mechanisch über Kugelventil auf der Druckseite.",
        halign="left", valign="top", fontsize=10)
print(f"geschrieben: {OUT}")

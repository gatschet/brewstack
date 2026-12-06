"""Schaltplan 6.1: Leistungsteil 230 V (brewstack).

Erzeugen:  .venv/bin/python hardware/schematics/leistung_230v.py
Ausgabe:   hardware/schematics/leistung_230v.svg
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

OUT = Path(__file__).with_suffix(".svg")

# Schienen (y-Koordinaten) und Farben nach IEC 60445
L_Y, N_Y, PE_Y = 12.0, 7.0, 4.0
C_L, C_N, C_PE = "#6d4c41", "#1565c0", "#2e7d32"
C_CTRL = "#757575"

X_IN, X_S1, X_J, X_SSR, X_OUT, X_E1 = 0, 2, 7, 14, 21, 24


def klemme(d, x, y, name, color, loc="left"):
    d += elm.Dot(open=True).at((x, y)).color(color).label(name, loc=loc, fontsize=10)


with schemdraw.Drawing(file=str(OUT), show=False) as d:
    d.config(fontsize=11, unit=2.5)

    # --- X0 Netzzuleitung ----------------------------------------------------
    d += elm.Label().at((X_IN - 0.4, L_Y + 1.6)).label("X0  Netzstecker T12\n3×1,5 mm²", halign="left")
    klemme(d, X_IN, L_Y, "L", C_L)
    klemme(d, X_IN, N_Y, "N", C_N)
    klemme(d, X_IN, PE_Y, "PE", C_PE)

    # --- S1 Hauptschalter 2-polig -------------------------------------------
    d += elm.Line().at((X_IN, L_Y)).tox(X_S1).color(C_L)
    s1l = elm.Switch().right().color(C_L)
    d += s1l
    d += elm.Line().at((X_IN, N_Y)).tox(X_S1).color(C_N)
    s1n = elm.Switch().right().color(C_N)
    d += s1n
    d += elm.Line().at(s1l.center).to(s1n.center).linestyle("--").color(C_CTRL)
    d += elm.Label().at((s1l.center[0], L_Y + 1.3)).label("S1  Hauptschalter\n2-polig 16 A")

    # --- L-Strang: Abzweig -> SSR1 -> X1 --------------------------------------
    d += elm.Line().at(s1l.end).tox(X_J).color(C_L)
    d += elm.Dot().color(C_L)
    j_l = d.here
    d += elm.Line().tox(X_SSR).color(C_L)
    ssr = (elm.Ic(pins=[elm.IcPin(pin="1", side="left", anchorname="p1"),
                        elm.IcPin(pin="2", side="right", anchorname="p2"),
                        elm.IcPin(pin="+3", side="top", pos=0.3, anchorname="in_p"),
                        elm.IcPin(pin="−4", side="top", pos=0.7, anchorname="in_n")],
                   size=(3.4, 1.8), leadlen=0.5,
                   label="SSR1\nnullspg.-schaltend")
           .anchor("p1").at((X_SSR, L_Y)).color(C_L))
    d += ssr
    d += elm.Line().at(ssr.in_p).up(0.8).linestyle("--").color(C_CTRL)
    d += elm.Line().at(ssr.in_n).up(0.8).linestyle("--").color(C_CTRL)
    d += elm.Label().at((X_SSR + 2.2, L_Y + 2.7)).label("Steuereingang 12 V\nüber Modul Q3 (6.2)", fontsize=10, color=C_CTRL)
    d += elm.Line().at(ssr.p2).tox(X_OUT).color(C_L)

    # --- N-Strang ------------------------------------------------------------
    d += elm.Line().at(s1n.end).tox(X_J + 2).color(C_N)
    d += elm.Dot().color(C_N)
    j_n = d.here
    d += elm.Line().tox(X_OUT).color(C_N)

    # --- PE-Schiene ----------------------------------------------------------
    d += elm.Line().at((X_IN, PE_Y)).tox(X_J + 4).color(C_PE).linestyle("--")
    d += elm.Dot().color(C_PE)
    j_pe = d.here
    d += elm.Line().tox(X_SSR + 2.2).color(C_PE).linestyle("--")
    d += elm.Dot().color(C_PE)
    d += elm.Line().toy(ssr.p1[1] - 0.9).color(C_PE).linestyle("--")
    d += elm.Label().at((X_SSR + 2.4, PE_Y + 1.6)).label("Kühlkörper\n(außen)", halign="left", fontsize=10, color=C_PE)
    d += elm.Line().at((X_SSR + 2.2, PE_Y)).tox(X_OUT).color(C_PE).linestyle("--")

    # --- X1 Einbaudose + E1 Einkocher ---------------------------------------
    klemme(d, X_OUT, L_Y, "", C_L)
    klemme(d, X_OUT, N_Y, "", C_N)
    klemme(d, X_OUT, PE_Y, "", C_PE)
    d += elm.Label().at((X_OUT, L_Y + 1.6)).label("X1  Einbaudose\nT13, 10 A")

    d += elm.Line().at((X_OUT, L_Y)).tox(X_E1).color(C_L)
    therm = elm.Switch(nc=True).down().length(2.5).color(C_L).label("Thermostat\n(Max., 30–100 °C)", loc="bottom", ofst=0.2)
    d += therm
    d += elm.Resistor().down().toy(N_Y).color(C_L).label("Heizung\n2100 W", loc="bottom", ofst=0.2)
    d += elm.Line().at((X_OUT, N_Y)).tox(X_E1).color(C_N)
    d += elm.Line().at((X_OUT, PE_Y)).tox(X_E1).color(C_PE).linestyle("--")
    gnd_e1 = elm.GroundChassis().at((X_E1, PE_Y)).color(C_PE).label("Gehäuse", loc="right", fontsize=10)
    d += gnd_e1
    d += elm.EncircleBox([therm, gnd_e1], padx=0.6, pady=0.6, includelabels=True).linestyle("--").color("#9e9e9e")
    d += elm.Label().at((X_E1 + 0.6, L_Y + 1.4)).label("E1  Einkocher\nPC-EKA 1283")

    # --- Steuerstromkreis: F1 -> G1 Netzteil --------------------------------
    PSU_TOP = 0.0
    psu12 = (elm.Ic(pins=[elm.IcPin(name="L", side="top", anchorname="L"),
                          elm.IcPin(name="N", side="top", anchorname="N"),
                          elm.IcPin(name="PE", side="top", anchorname="PE"),
                          elm.IcPin(name="0 V", side="right", pos=0.3, anchorname="vn"),
                          elm.IcPin(name="+12 V", side="right", pos=0.7, anchorname="vp")],
                     size=(6, 2.8), pinspacing=2, leadlen=0.6,
                     label="G1  HDR-30-12\n12 V / 2 A")
             .anchor("L").at((X_J, PSU_TOP)))
    d += psu12
    psu5 = (elm.Ic(pins=[elm.IcPin(name="L", side="top", anchorname="L"),
                         elm.IcPin(name="N", side="top", anchorname="N"),
                         elm.IcPin(name="PE", side="top", anchorname="PE"),
                         elm.IcPin(name="0 V", side="right", pos=0.3, anchorname="vn"),
                         elm.IcPin(name="+5 V", side="right", pos=0.7, anchorname="vp")],
                    size=(6, 2.8), pinspacing=2, leadlen=0.6,
                    label="G2  HDR-15-5\n5 V / 12 W")
            .anchor("L").at((X_J + 12, PSU_TOP)))
    d += psu5
    d += elm.Line().at(j_l).toy(PSU_TOP + 3.2).color(C_L)
    d += elm.Fuse().down().toy(PSU_TOP + 0.6).color(C_L).label("F1\n1 A T", loc="bottom", ofst=0.2)
    supply_l = d.here
    d += elm.Line().at(supply_l).toy(psu12.L[1]).color(C_L)
    d += elm.Wire("|-").at(supply_l).to(psu5.L).color(C_L)
    d += elm.Wire("|-").at(j_n).to(psu12.N).color(C_N)
    d += elm.Wire("|-").at(j_n).to(psu5.N).color(C_N)
    d += elm.Wire("|-").at(j_pe).to(psu12.PE).color(C_PE).linestyle("--")
    d += elm.Wire("|-").at(j_pe).to(psu5.PE).color(C_PE).linestyle("--")
    d += elm.Line().at(psu12.vp).right(1.5)
    d += elm.Label().label("→ 6.2: +12 V", loc="right", halign="left")
    d += elm.Line().at(psu12.vn).right(1.5)
    d += elm.Label().label("→ 6.2: 0 V-12", loc="right", halign="left")
    d += elm.Line().at(psu5.vp).right(1.5)
    d += elm.Label().label("→ 6.2: +5 V / M5", loc="right", halign="left")
    d += elm.Line().at(psu5.vn).right(1.5)
    d += elm.Label().label("→ 6.2: 0 V-5 / M5", loc="right", halign="left")

    # --- Legende -------------------------------------------------------------
    d += elm.Label().at((X_IN - 0.4, PSU_TOP - 4.2)).label(
        "Leiterfarben: L braun · N blau · PE grün gestrichelt · Steuer-/Wirkverbindung grau gestrichelt.   "
        "K1 ist vorerst nicht verbaut. Bei leitend ausgefallenem SSR trennt nur der manuelle Hauptschalter S1.",
        halign="left", valign="top", fontsize=10)

print(f"geschrieben: {OUT}")

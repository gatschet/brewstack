# brewstack 🍺

Less guesswork, better beer. **brewstack** upgrades a humble **ProfiCook PC-EKA 1283** kettle into a compact, automated K-RIMS brewing rig. Driven by an **M5Stack**, thermostat-style hysteresis control, an SSR, and a 12V recirculation pump, it keeps your mash steps right on target from dough-in to mash-out.

## Brewing Terms

- **BIAB (Brew in a Bag):** The grain is mashed inside a fine mesh bag (here: *The Brew Bag, 35 L*) placed directly in the kettle. Lifting the bag replaces separate mash and lauter tuns.
- **RIMS (Recirculating Infusion Mash System):** Wort is pumped continuously out of the mash and back on top of the grain bed. In a classic RIMS it passes through a separate external heater on the way, which keeps the temperature even and the mash easy to control.
- **K-RIMS (Kettle RIMS):** A RIMS variant *without* an external heater. The kettle's own heating element heats the wort, and the pump only circulates it from the kettle outlet back into the kettle. This is what brewstack does, combined with BIAB.
- **Mash steps:** Holding the mash at defined temperatures for defined times (e.g. 63 °C → 72 °C), controlled automatically by the firmware.
- **Hysteresis control:** A simple on/off control. The heater switches on when the temperature drops below the target by a set margin and switches off shortly before the target is reached, so the kettle's residual heat does not overshoot. A small hysteresis band prevents constant switching.
- **SSR (Solid State Relay):** An electronic switch that toggles the heater silently and without mechanical wear, well suited to frequent switching.

## Features

- **Kettle outlet without extra drilling:** A 3/8" SUS304 stainless ball valve assembly is fitted into the kettle's existing 18 mm hole.
- **Active recirculation (K-RIMS):** A 12V food-grade brushless pump and a 1/2" stainless throttling valve circulate the wort continuously during mashing.
- **Precise temperature control:** The M5Stack reads a DS18B20 probe and drives an SSR-40DA that switches the kettle's 2000 W heater.

## Repository Structure

- `bom/` – Bill of materials (Excel / CSV) with parts, specifications and assembly order.
- `hardware/` – Control cabinet wiring diagrams, M5Stack pinout, 230V / 12V safety layout.
- `firmware/` – M5Stack firmware (mash step profiles, temperature control loop, pump control).
- `docs/` – Build logs, assembly notes and brew day checklists.

## Documentation
- [Systemarchitektur und Funktionsbeschreibung](docs/systemarchitektur_funktionsbeschreibung_brewstack.md)

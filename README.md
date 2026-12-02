# brewstack 🍺

DIY automated **K-RIMS & BIAB** homebrewing system powered by an **M5Stack** controller, PID temperature control, SSR, and a 12V recirculation pump — built around a **ProfiCook PC-EKA 1283** kettle without drilling.

## Features
- **No-Drill Kettle Modification:** 3/8" SUS304 stainless steel ball valve assembly fitted directly into the existing 18 mm kettle hole.
- **BIAB + Active Recirculation (K-RIMS):** Uses *The Brew Bag (35 L)* combined with a 12V food-grade brushless pump and a 1/2" stainless throttling valve for continuous wort circulation during mashing.
- **Precise Temperature Control:** M5Stack controller with DS18B20 temperature probe and SSR-40DA switching the 2000 W analog kettle heater.

## Repository Structure
- `bom/` – Bill of Materials (Excel / CSV) including parts, specifications, and assembly order.
- `hardware/` – Control cabinet wiring diagrams, M5Stack pinout, and 230V / 12V safety layout.
- `firmware/` – M5Stack firmware (mash step profiles, PID control loop, pump control).
- `docs/` – Build logs, assembly notes, and brew day checklists.

## Safety Disclaimer
This project involves **230V AC mains voltage**, high-temperature liquids (up to 100 °C), and DIY electrical enclosures. Ensure proper grounding (PE), RCD protection, and compliance with local electrical safety standards before operating.
# CoreS3 programmieren

## Voraussetzungen

- M5Stack CoreS3 SE
- Windows-PC und ein USB-C-Datenkabel
- Python 3.12
- PlatformIO

PlatformIO einmalig installieren:

```powershell
python -m pip install --user platformio
```

Auf diesem Rechner liegt der PlatformIO-Cache in `C:\pio`. Deshalb vor den
folgenden Befehlen in einem neu geöffneten Terminal:

```powershell
$env:PLATFORMIO_CORE_DIR = "C:\pio"
```

## Projekt öffnen

Das Firmware-Projekt liegt in diesem Ordner. In IntelliJ den Ordner
`firmware\` öffnen oder im Terminal:

```powershell
cd C:\Users\pascal.gatschet\IdeaProjects\brewstack\firmware
```

Der Quellcode befindet sich üblicherweise in `src\`. Plattform, Bibliotheken
und Board-Konfiguration stehen in `platformio.ini`.

## Kompilieren

Das Board muss zum Kompilieren nicht angeschlossen sein:

```powershell
python -m platformio run
```

Bei Erfolg endet die Ausgabe mit `SUCCESS`. Die fertige Firmware wird unter
`.pio\build\cores3\firmware.bin` erzeugt.

## Auf das CoreS3 hochladen

1. CoreS3 per USB-C-Datenkabel mit dem PC verbinden.
2. Während des Flashens nur über USB-C versorgen. Keine zusätzliche
   5-V-Einspeisung am M5-Bus anschließen.
3. Im Ordner `firmware\` ausführen:

   ```powershell
   python -m platformio run -t upload
   ```

PlatformIO ermittelt den seriellen Anschluss normalerweise selbst. Falls die Verbindung nicht automatisch aufgebaut wird, den Port prüfen:

```powershell
python -m platformio device list
```

Danach den erkannten Port direkt angeben, zum Beispiel:

```powershell
python -m platformio run -t upload --upload-port COM5
```

## Serielle Ausgabe ansehen

```powershell
python -m platformio device monitor
```

Den Monitor mit `Strg+C` beenden. Bei Bedarf den Port angeben:

```powershell
python -m platformio device monitor --port COM5
```

Der serielle Monitor und ein Upload können nicht gleichzeitig denselben Port
verwenden. Daher zuerst den Monitor beenden und danach neu hochladen.

## Kompilieren, Hochladen und Monitor

PlatformIO kann nacheinander kompilieren und hochladen:

```powershell
python -m platformio run -t upload
```

Danach separat:

```powershell
python -m platformio device monitor
```

## Typische Probleme

### `pio` wird nicht gefunden

Die Modulform verwenden, die von der Installation unabhängig ist:

```powershell
python -m platformio run
```

### Kein COM-Port vorhanden

- Anderes USB-C-Kabel verwenden; manche Kabel können nur laden.
- Kabel direkt am PC statt an einem USB-Hub anschließen.
- Im Windows-Geräte-Manager unter **Anschlüsse (COM & LPT)** nach
  **USB Serial Device** suchen.
- CoreS3 aus- und wieder anstecken.

### Upload bleibt hängen

Beim Beginn des Uploads kurz die Reset-/Boot-Taste am CoreS3 drücken. Danach
das Gerät mit Strom verbinden lassen und den Upload erneut starten.

### Änderungen aus `main.cpp` fehlen

Nach jeder Änderung zuerst neu kompilieren und hochladen:

```powershell
python -m platformio run -t upload
```

## Hinweise für den Betrieb am M5-Bus

Für den Betrieb über den M5-Bus:

- weder USB-C noch M5-Bus gleichzeitig mit 5 V versorgen;
- Ausgänge erst nach Prüfung der Verdrahtung aktivieren;
- bei angeschlossener Leistungselektronik alle einschlägigen
  Sicherheitsvorkehrungen beachten.

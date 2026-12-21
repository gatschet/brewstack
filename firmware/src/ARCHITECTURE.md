# Firmware-Architektur

```mermaid
classDiagram
    direction TB

    class Main {
        <<main.cpp>>
        +setup()
        +loop()
    }

    class Config {
        <<config.h>>
        +CONTENT_WIDTH
        +MENU_X, MENU_WIDTH, MENU_ITEM_HEIGHT
        +PIN_PUMP
        +DEFAULT_PAGE
        +COLOR_*
        +SOUND_SAMPLE_RATE, SOUND_SAMPLES
    }

    class Boot {
        <<namespace boot>>
        +run()
    }

    class Splash {
        <<namespace boot>>
        +show()
    }

    class Bubble {
        <<struct, privat in splash.cpp>>
        +x, y, radius, speed
    }

    class App {
        <<namespace app>>
        +update()
    }

    class AppState {
        <<app_state.h>>
        +Page activePage
        +setPage(Page)
    }

    class Page {
        <<enumeration>>
        PUMP
        TEMPERATURE
        MONITORING
    }

    class Pump {
        <<namespace output>>
        -bool running
        -uint32_t startedAt
        -uint32_t runTimeMs
        +init()
        +toggle()
        +isRunning() bool
        +runtimeMs() uint32_t
    }

    class Heater {
        <<namespace output>>
        +init()
        +set(bool)
        +isOn() bool
    }

    class Temperature {
        <<namespace input>>
        +init()
        +update()
        +isValid() bool
        +celsius() float
    }

    class Regulator {
        <<namespace control>>
        +update()
        +setEnabled(bool)
        +isEnabled() bool
        +adjustTarget(float)
        +target() float
        +status() Status
    }

    class Sound {
        <<namespace output>>
        -int16_t buttonSound[]
        +prepare()
        +playButton()
    }

    class Menu {
        <<namespace ui>>
        +draw()
        +hitTest(x, y) int
    }

    class Screen {
        <<namespace ui>>
        +drawScreen()
        +drawContent()
    }

    class PagePump {
        <<namespace pages>>
        +draw()
        +drawRuntime()
        +update()
        +handleTouch(x, y) bool
    }

    class PageTemperature {
        <<namespace pages>>
        +draw()
        +update()
        +handleTouch(x, y) bool
    }

    class RestTimer {
        <<namespace>>
        +start()
        +stop()
        +adjustDuration(delta)
        +update()
    }
    class PageRest {
        <<namespace>>
        +draw()
        +update()
        +handleTouch(x, y)
    }

    class PageMonitoring {
        <<namespace pages>>
        +draw()
        +update()
        +handleTouch(x, y) bool
    }

    Main --> Boot : setup
    Main --> App : loop

    Boot --> Pump : init
    Boot --> Heater : init
    Boot --> Temperature : init
    App --> Temperature : update
    App --> Regulator : update
    App --> RestTimer : update
    RestTimer --> Temperature : liest Ist
    PageRest --> RestTimer
    App --> PageRest
    Screen --> PageRest
    Regulator --> Temperature : liest Ist
    Regulator --> Heater : schaltet
    Regulator --> Pump : Verriegelung
    PageTemperature --> Regulator
    PageTemperature --> Temperature
    PageMonitoring --> Heater : liest Status
    PageMonitoring --> Temperature : liest Ist
    Boot --> Sound : prepare
    Boot --> Splash : show
    Boot --> Screen : drawScreen
    Splash --> Bubble

    App --> AppState
    App --> Menu : hitTest
    App --> Screen
    App --> Sound : playButton
    App --> PagePump : update / touch
    App --> PageTemperature
    App --> PageMonitoring

    AppState --> Page
    Screen --> Menu
    Screen --> AppState
    Screen --> PagePump
    Screen --> PageTemperature
    Screen --> PageMonitoring
    Menu --> AppState

    PagePump --> Pump : liest Status, toggle
    PagePump --> Sound : playButton
    PageMonitoring --> Pump : liest Status

    AppState ..> Config : DEFAULT_PAGE
    Splash ..> Config
    Menu ..> Config
    PagePump ..> Config
    PageTemperature ..> Config
    PageMonitoring ..> Config
    Pump ..> Config
    Sound ..> Config
```

## Verzeichnisse
```
src/
├── main.cpp            setup() -> Boot::run(), loop() -> App::update()
├── config.h
├── app/                app.h/.cpp, app_state.h/.cpp
├── boot/               boot.h/.cpp, splash.h/.cpp
├── input/              temperature.h/.cpp (DS18B20)
├── output/             pump, heater, sound (.h/.cpp)
├── control/            regulator, rest_timer (.h/.cpp)
├── ui/                 menu.h/.cpp, screen.h/.cpp
└── pages/              page_pump, page_temperature, page_rest, page_monitoring (.h/.cpp)
```

## Regeln
- `output/` (Pump, Sound) kennt keine UI; Abhängigkeiten gehen nur von `pages`/`ui`/`app` nach `output`.
- `Boot` ist allein für die Startreihenfolge zuständig (Hardware-Init, Splash, erster Screen). `Splash` ist reine Animation.
- Jede Page bietet `draw()`, `update()` und `handleTouch(x, y)`.
- Startseite wird über `DEFAULT_PAGE` in `config.h` festgelegt.
- Monitoring liest den echten Pumpen-, Heizungs- und Temperaturstatus.
- Die Heizung wird nur über `control::Regulator` geschaltet: nur bei laufender Pumpe, gültigem Fühler und ohne Fehler. Fehler (Fühler, Übertemperatur) bleiben bis zum Ausschalten der Regelung bestehen; nach einem Neustart ist die Regelung immer aus.

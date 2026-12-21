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

    class PageMonitoring {
        <<namespace pages>>
        +draw()
        +update()
        +handleTouch(x, y) bool
    }

    Main --> Boot : setup
    Main --> App : loop

    Boot --> Pump : init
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
├── output/             pump.h/.cpp, sound.h/.cpp
├── ui/                 menu.h/.cpp, screen.h/.cpp
└── pages/              page_pump, page_temperature, page_monitoring (.h/.cpp)
```

## Regeln
- `output/` (Pump, Sound) kennt keine UI; Abhängigkeiten gehen nur von `pages`/`ui`/`app` nach `output`.
- `Boot` ist allein für die Startreihenfolge zuständig (Hardware-Init, Splash, erster Screen). `Splash` ist reine Animation.
- Jede Page bietet `draw()`, `update()` und `handleTouch(x, y)`.
- Startseite wird über `DEFAULT_PAGE` in `config.h` festgelegt.
- Monitoring liest den echten Pumpenstatus über `output::Pump`.

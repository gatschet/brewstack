#include <M5Unified.h>
#include <math.h>

enum class Page {
    PUMP = 0,
    TEMPERATURE = 1,
    MONITORING = 2
};

struct Bubble {
    int32_t x;
    int32_t y;
    int32_t radius;
    int32_t speed;
};

constexpr int32_t CONTENT_WIDTH = 238;
constexpr int32_t MENU_X = 240;
constexpr int32_t MENU_WIDTH = 80;
constexpr int32_t MENU_ITEM_HEIGHT = 80;
constexpr uint8_t PIN_PUMP = 9;
constexpr int32_t PUMP_BUTTON_X = 18;
constexpr int32_t PUMP_BUTTON_Y = 70;
constexpr int32_t PUMP_BUTTON_W = 202;
constexpr int32_t PUMP_BUTTON_H = 82;

constexpr uint32_t COLOR_BACKGROUND = 0x111820;
constexpr uint32_t COLOR_SURFACE = 0x202A33;
constexpr uint32_t COLOR_MENU = 0x182129;
constexpr uint32_t COLOR_GOLD = 0xE0A526;
constexpr uint32_t COLOR_GOLD_DARK = 0x8C6317;
constexpr uint32_t COLOR_TEXT = 0xF4EEDF;
constexpr uint32_t COLOR_MUTED = 0x9AA6AA;
constexpr uint32_t COLOR_SUCCESS = 0x3AA76D;
constexpr uint32_t COLOR_DANGER = 0xC54B4B;
constexpr uint32_t SOUND_SAMPLE_RATE = 22050;
constexpr size_t SOUND_SAMPLES = 1213;

int16_t buttonSound[SOUND_SAMPLES];

Page activePage = Page::PUMP;
bool pumpRunning = false;
uint32_t pumpStartedAt = 0;
uint32_t pumpRunTimeMs = 0;
uint32_t lastTimerRenderAt = 0;

void drawBeerSplash() {
    constexpr int32_t glassX = 115;
    constexpr int32_t glassY = 70;
    constexpr int32_t glassW = 90;
    constexpr int32_t glassH = 125;

    Bubble bubbles[] = {
        {139, 175, 3, 3},
        {157, 155, 2, 2},
        {180, 185, 4, 3},
        {193, 145, 2, 4},
        {168, 125, 3, 2}
    };

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(3);
    M5.Display.drawString("brewstack", M5.Display.width() / 2, 28);

    for (int frame = 0; frame < 40; ++frame) {
        M5.Display.fillRoundRect(
            glassX, glassY, glassW, glassH, 7, TFT_BLACK);
        M5.Display.fillRoundRect(
            glassX + 8, glassY + 28,
            glassW - 16, glassH - 36, 4, TFT_GOLD);
        M5.Display.drawRoundRect(
            glassX, glassY, glassW, glassH, 7, TFT_WHITE);
        M5.Display.fillRoundRect(
            glassX + 3, glassY + 3,
            glassW - 6, 29, 6, TFT_WHITE);

        for (auto &bubble : bubbles) {
            bubble.y -= bubble.speed;
            if (bubble.y < glassY + 27) {
                bubble.y = glassY + glassH - 15;
            }
            M5.Display.drawCircle(
                bubble.x, bubble.y, bubble.radius, TFT_WHITE);
        }

        M5.Display.setTextSize(2);
        M5.Display.drawString(
            "Prost! System startet...",
            M5.Display.width() / 2, 222);
        delay(70);
    }
}

void drawPumpPage() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Umwälz-Pumpe", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);

    M5.Display.fillRoundRect(
        PUMP_BUTTON_X + 3, PUMP_BUTTON_Y + 4,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 16, TFT_BLACK);
    M5.Display.fillRoundRect(
        PUMP_BUTTON_X, PUMP_BUTTON_Y,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 12,
        pumpRunning ? COLOR_DANGER : COLOR_SUCCESS);
    M5.Display.drawRoundRect(
        PUMP_BUTTON_X, PUMP_BUTTON_Y,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 12, COLOR_TEXT);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(4);
    M5.Display.drawString(
        pumpRunning ? "AUS" : "EIN",
        PUMP_BUTTON_X + PUMP_BUTTON_W / 2,
        PUMP_BUTTON_Y + PUMP_BUTTON_H / 2);

    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(
        pumpRunning ? COLOR_SUCCESS : COLOR_MUTED, COLOR_BACKGROUND);
    M5.Display.drawString(
        pumpRunning ? "Status: LAEUFT" : "Status: AUS", 18, 174);
    M5.Display.fillCircle(205, 180, 5,
                           pumpRunning ? COLOR_SUCCESS : COLOR_MUTED);
}

void drawPumpRuntime() {
    const uint32_t runtime = pumpRunTimeMs +
        (pumpRunning ? millis() - pumpStartedAt : 0);
    const uint32_t totalSeconds = runtime / 1000;
    const uint32_t minutes = totalSeconds / 60;
    const uint32_t seconds = totalSeconds % 60;
    char value[24];
    snprintf(value, sizeof(value), "Laufzeit: %02lu:%02lu",
             static_cast<unsigned long>(minutes),
             static_cast<unsigned long>(seconds));

    M5.Display.fillRoundRect(12, 199, 214, 31, 8, COLOR_SURFACE);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_SURFACE);
    M5.Display.setTextSize(2);
    M5.Display.drawString(value, 22, 208);
}

void drawTemperaturePage() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Temperatur", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    M5.Display.drawString("REGELUNG", 12, 63);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Ist: --.- C", 12, 100);
    M5.Display.drawString("Soll: --.- C", 12, 130);
}

void drawMonitoringPage() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Ueberwachung", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);
    M5.Display.setTextSize(2);
    M5.Display.drawRoundRect(12, 65, 214, 42, 8, COLOR_SURFACE);
    M5.Display.drawString("Pumpe: AUS", 24, 78);
    M5.Display.drawRoundRect(12, 116, 214, 42, 8, COLOR_SURFACE);
    M5.Display.drawString("Heizung: AUS", 24, 129);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    M5.Display.drawString("Temperatur: --.- C", 12, 182);
}

void drawContent() {
    M5.Display.fillRect(
        0, 0, CONTENT_WIDTH, M5.Display.height(), COLOR_BACKGROUND);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.setTextSize(3);

    switch (activePage) {
        case Page::PUMP:
            drawPumpPage();
            drawPumpRuntime();
            break;
        case Page::TEMPERATURE:
            drawTemperaturePage();
            break;
        case Page::MONITORING:
            drawMonitoringPage();
            break;
    }
}

void drawMenu() {
    const char *labels[] = {"Pumpe", "Temp.", "Watch"};

    M5.Display.fillRect(
        MENU_X, 0, MENU_WIDTH, M5.Display.height(), COLOR_MENU);

    for (int index = 0; index < 3; ++index) {
        const int32_t y = index * MENU_ITEM_HEIGHT + 7;
        const bool active = index == static_cast<int>(activePage);

        M5.Display.fillRoundRect(
            MENU_X + 5, y, MENU_WIDTH - 10, MENU_ITEM_HEIGHT - 14, 12,
            active ? COLOR_GOLD_DARK : COLOR_SURFACE);
        if (active) {
            M5.Display.drawRoundRect(
                MENU_X + 5, y, MENU_WIDTH - 10,
                MENU_ITEM_HEIGHT - 14, 12, COLOR_GOLD);
        }
        M5.Display.setTextDatum(MC_DATUM);
        M5.Display.setTextColor(active ? COLOR_TEXT : COLOR_MUTED);
        M5.Display.setTextSize(2);
        M5.Display.drawString(
            labels[index], MENU_X + MENU_WIDTH / 2,
            y + (MENU_ITEM_HEIGHT - 14) / 2);
    }
}

void drawScreen() {
    M5.Display.fillScreen(COLOR_BACKGROUND);
    drawMenu();
    drawContent();
}

void playButtonSound() {
    M5.Speaker.playRaw(
        buttonSound, SOUND_SAMPLES, SOUND_SAMPLE_RATE,
        false, 1, -1, true);
}

void prepareButtonSound() {
    constexpr float frequency = 660.0f;
    constexpr float amplitude = 1600.0f;
    constexpr size_t fadeSamples = 220;

    for (size_t index = 0; index < SOUND_SAMPLES; ++index) {
        float envelope = 1.0f;
        if (index < fadeSamples) {
            envelope = static_cast<float>(index) / fadeSamples;
        } else if (index >= SOUND_SAMPLES - fadeSamples) {
            envelope = static_cast<float>(SOUND_SAMPLES - index - 1) /
                       fadeSamples;
        }

        const float phase = 2.0f * PI * frequency * index /
                            SOUND_SAMPLE_RATE;
        buttonSound[index] = static_cast<int16_t>(
            sinf(phase) * amplitude * envelope);
    }
}

void setup() {
    pinMode(PIN_PUMP, OUTPUT);
    digitalWrite(PIN_PUMP, LOW);

    auto config = M5.config();
    M5.begin(config);

    Serial.begin(115200);
    M5.Speaker.setVolume(96);
    prepareButtonSound();
    drawBeerSplash();
    drawScreen();
}

void togglePump() {
    const uint32_t now = millis();
    if (pumpRunning) {
        pumpRunTimeMs += now - pumpStartedAt;
    } else {
        pumpStartedAt = now;
    }

    pumpRunning = !pumpRunning;
    digitalWrite(PIN_PUMP, pumpRunning ? HIGH : LOW);
    drawContent();

    Serial.printf("Pumpe: %s\n", pumpRunning ? "EIN" : "AUS");
}

void loop() {
    M5.update();

    if (activePage == Page::PUMP &&
        pumpRunning &&
        millis() - lastTimerRenderAt >= 1000) {
        lastTimerRenderAt = millis();
        drawPumpRuntime();
    }

    if (M5.Touch.getCount() == 0) {
        return;
    }

    const auto touch = M5.Touch.getDetail();
    if (!touch.wasPressed()) {
        return;
    }

    if (activePage == Page::PUMP &&
        touch.x >= PUMP_BUTTON_X &&
        touch.x <= PUMP_BUTTON_X + PUMP_BUTTON_W &&
        touch.y >= PUMP_BUTTON_Y &&
        touch.y <= PUMP_BUTTON_Y + PUMP_BUTTON_H) {
        playButtonSound();
        togglePump();
        return;
    }

    if (touch.x < MENU_X) {
        return;
    }

    const int index = touch.y / MENU_ITEM_HEIGHT;
    if (index < 0 || index >= 3 ||
        activePage == static_cast<Page>(index)) {
        return;
    }

    activePage = static_cast<Page>(index);
    playButtonSound();
    drawMenu();
    drawContent();
    Serial.printf("Seite: %d\n", index + 1);
}

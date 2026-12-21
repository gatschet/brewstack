#include "boot/splash.h"

#include <M5Unified.h>

namespace splash {

namespace {

struct Bubble {
    int32_t x;
    int32_t y;
    int32_t radius;
    int32_t speed;
};

}  // namespace

// Plays the animated beer glass (blocking, about 3 seconds).
void show() {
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

}  // namespace splash

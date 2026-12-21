#include "output/sound.h"

#include <M5Unified.h>
#include <math.h>

#include "config.h"

namespace sound {

namespace {
int16_t buttonSound[SOUND_SAMPLES];
}

// Generates the button beep (sine wave with fade in/out) into a buffer.
void prepare() {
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

// Plays the prepared button beep (non-blocking).
void playButton() {
    M5.Speaker.playRaw(
        buttonSound, SOUND_SAMPLES, SOUND_SAMPLE_RATE,
        false, 1, -1, true);
}

}  // namespace sound

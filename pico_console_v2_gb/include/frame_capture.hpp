#pragma once

#include "peanut_gb.h"

// Owned exclusively by the emulation core. No PSRAM writes during gameplay.
class FrameCapture {
public:
    uint16_t pixels[LCD_WIDTH * LCD_HEIGHT];

    void begin(gb_s& gb) {
        saved_interlace = gb.direct.interlace;
        saved_frame_skip = gb.direct.frame_skip;
        gb.direct.interlace = false;
        gb.direct.frame_skip = false;
        // A disabled LCD may produce no callbacks; never save an older frame.
        memset(pixels, 0xff, sizeof pixels);
        active = true;
    }

    bool collect(unsigned line, const uint8_t* source,
                 const uint16_t palette[3][4]) {
        if (!active) return false;
        for (unsigned x = 0; x < LCD_WIDTH; ++x) {
            pixels[line * LCD_WIDTH + x] =
                palette[(source[x] & LCD_PALETTE_ALL) >> 4][source[x] & 3];
        }
        return true;
    }

    void finish(gb_s& gb) {
        active = false;
        gb.direct.interlace = saved_interlace;
        gb.direct.frame_skip = saved_frame_skip;
    }

private:
    bool active = false;
    bool saved_interlace = false;
    bool saved_frame_skip = false;
};

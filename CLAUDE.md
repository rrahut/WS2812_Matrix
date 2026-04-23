# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Arduino sketch for a SEEED XIAO ESP32C6 driving a WS2812B 8×32 LED matrix (256 LEDs). Built incrementally as a series of MVPs. End goal: WiFi-connected device with web UI for animations, clock, and scrolling text.

## Build & Flash

Arduino IDE project — no CLI build system. Open `WS2812_Matrix/WS2812_Matrix.ino`.

**Board**: Tools → Board → esp32 → XIAO_ESP32C6  
**Upload**: Ctrl+U  
**Serial monitor**: 115200 baud

**Required libraries** (Tools → Manage Libraries):
- FastLED ≥ 3.7
- FastLED_NeoMatrix (Marc Merlin)
- Adafruit GFX Library (Adafruit)
- Framebuffer_GFX (Marc Merlin)

Verification is done by flashing and observing serial output + LED behaviour — no automated tests.

## MVP status

| MVP | Status | Scope |
|-----|--------|-------|
| MVP0 | Complete | FastLED hookup, raw serpentine mapping verified on hardware |
| MVP1 | Complete | `matrix.h/cpp` XY abstraction, fill/checkerboard/sweep patterns |
| MVP2 | Complete | FastLED_NeoMatrix integration, Adafruit GFX fonts, static text |
| MVP3+ | Not yet scoped | |

## Hardware facts (confirmed on physical hardware)

- **Wiring**: column-major serpentine — even columns top→bottom, odd columns bottom→top
- **LED 0**: top-left corner
- **Color order**: GRB (confirmed correct with `FastLED.addLeds<WS2812B, LED_PIN, GRB>`)
- **NEO_MATRIX_FLAGS**: `NEO_MATRIX_TOP + NEO_MATRIX_LEFT + NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG`

## FastLED_NeoMatrix notes

- `matrix.setCursor(x, y)` — Y is the **top of the glyph**, not the baseline. Use `y=1` for a 1px top margin with the default 5×7 font on the 8px-tall matrix.
- Text color uses `matrix.Color(r, g, b)` (returns RGB565 uint16_t for Adafruit GFX).
- Call `matrix.show()` to push frame to LEDs (not `FastLED.show()`).
- `matrix.setTextWrap(false)` is set in `matrixSetup()` — required for scrolling later.

## Config

| Define | Default | Purpose |
|--------|---------|---------|
| `LED_PIN` | 2 | GPIO data pin — change here if rewired |
| `BRIGHTNESS` | 5 | ~2%; raise only when on external 5V supply |
| `NEO_MATRIX_FLAGS` | see config.h | Matrix layout flags for FastLED_NeoMatrix |

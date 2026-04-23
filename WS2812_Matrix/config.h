#pragma once

#define LED_PIN       2    // GPIO2 — change if rewired
#define MATRIX_WIDTH  32
#define MATRIX_HEIGHT 8
#define LED_COUNT     256  // 32 * 8

#define BRIGHTNESS    5    // ~2% — safe for USB-C power; raise only when on external 5V supply

// FastLED_NeoMatrix layout flags:
//   COLUMNS  — strip increments down/up each column (column-major)
//   ZIGZAG   — alternating direction per column (serpentine)
//   TOP+LEFT — LED 0 is at the top-left corner
#define NEO_MATRIX_FLAGS (NEO_MATRIX_TOP + NEO_MATRIX_LEFT + \
                          NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG)

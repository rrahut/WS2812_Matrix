#include "matrix.h"

CRGB leds[LED_COUNT];

// NEO_MATRIX_FLAGS (defined in config.h) configures column-major serpentine layout:
//   even columns top→bottom, odd columns bottom→top, origin at top-left.
FastLED_NeoMatrix matrix(leds, MATRIX_WIDTH, MATRIX_HEIGHT, NEO_MATRIX_FLAGS);

void matrixSetup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, LED_COUNT);
  FastLED.setBrightness(BRIGHTNESS);
  matrix.begin();
  matrix.setTextWrap(false);  // prevent text wrapping at right edge (needed for scrolling later)
  matrix.show();
}

void setPixel(int x, int y, CRGB color) {
  // drawPixel takes a 16-bit RGB565 colour; Color() converts from 8-bit RGB.
  matrix.drawPixel(x, y, matrix.Color(color.r, color.g, color.b));
}

void fillMatrix(CRGB color) {
  matrix.fillScreen(matrix.Color(color.r, color.g, color.b));
}

void clearMatrix() {
  matrix.fillScreen(0);
}

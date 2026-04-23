// MVP2 — FastLED_NeoMatrix integration + static text rendering
// Board : SEEED XIAO ESP32C6
// Libs  : FastLED >= 3.7, FastLED_NeoMatrix, Adafruit GFX Library, Framebuffer_GFX
//
// Test sequence (loops continuously):
//   1. Column sweep  — verify NEO_MATRIX_COLUMNS + ZIGZAG flags (should move left→right)
//   2. Row sweep     — verify Y axis (should move top→bottom)
//   3. Static text   — "HI" in white; confirms font fits 8px height
//   4. Digit scan    — cycles 0–9, one digit at a time
//   5. Alpha scan    — cycles A–Z, one letter at a time

#include <FastLED.h>
#include <FastLED_NeoMatrix.h>
#include "config.h"
#include "matrix.h"

// ── Setup ─────────────────────────────────────────────────────────────────────

void setup() {
  Serial.begin(115200);
  matrixSetup();
  Serial.println("MVP2 ready");
}

// ── Main loop ─────────────────────────────────────────────────────────────────

void loop() {
  testColumnSweep();
  testRowSweep();
  testStaticText();
  testDigitScan();
  testAlphaScan();
}

// ── Test 1: Column sweep ──────────────────────────────────────────────────────
// Expected: one vertical strip at a time, left→right, rainbow hues.
// Wrong flags: columns appear in wrong order or direction.

void testColumnSweep() {
  Serial.println("Test: column sweep — rainbow stripes left to right");
  for (int x = 0; x < MATRIX_WIDTH; x++) {
    clearMatrix();
    uint8_t hue = (x * 256) / MATRIX_WIDTH;
    CRGB color = CHSV(hue, 255, 255);
    for (int y = 0; y < MATRIX_HEIGHT; y++) {
      setPixel(x, y, color);
    }
    matrix.show();
    delay(100);
  }
  clearMatrix();
  matrix.show();
  delay(300);
}

// ── Test 2: Row sweep ─────────────────────────────────────────────────────────
// Expected: one horizontal strip at a time, top→bottom, rainbow hues.

void testRowSweep() {
  Serial.println("Test: row sweep — rainbow stripes top to bottom");
  for (int y = 0; y < MATRIX_HEIGHT; y++) {
    clearMatrix();
    uint8_t hue = (y * 256) / MATRIX_HEIGHT;
    CRGB color = CHSV(hue, 255, 255);
    for (int x = 0; x < MATRIX_WIDTH; x++) {
      setPixel(x, y, color);
    }
    matrix.show();
    delay(400);
  }
  clearMatrix();
  matrix.show();
  delay(300);
}

// ── Test 3: Static text ───────────────────────────────────────────────────────
// Expected: "HI" appears in WHITE, 7px tall with 1px margin at the bottom.
// Default GFX font is 7px tall; Y=0 starts at the top row leaving 1px at bottom.
// A proper 8px custom font is planned for a later MVP.

void testStaticText() {
  Serial.println("Test: static text — should show WHITE 'HI'");
  clearMatrix();
  matrix.setCursor(1, 0);                          // x=1 px from left, y=0 (top of glyph)
  matrix.setTextColor(matrix.Color(200, 200, 200)); // white
  matrix.print("HI");
  matrix.show();
  delay(3000);
  clearMatrix();
  matrix.show();
  delay(300);
}

// ── Test 4: Digit scan ────────────────────────────────────────────────────────
// Expected: digits 0–9, each shown in GREEN for 800 ms.

void testDigitScan() {
  Serial.println("Test: digit scan — GREEN digits 0-9");
  for (char c = '0'; c <= '9'; c++) {
    clearMatrix();
    matrix.setCursor(1, 0);
    matrix.setTextColor(matrix.Color(0, 180, 0)); // green
    matrix.print(c);
    matrix.show();
    Serial.print("  digit: "); Serial.println(c);
    delay(800);
  }
  clearMatrix();
  matrix.show();
  delay(300);
}

// ── Test 5: Alphabet scan ─────────────────────────────────────────────────────
// Expected: letters A–Z, each shown in CYAN for 600 ms.

void testAlphaScan() {
  Serial.println("Test: alphabet scan — CYAN letters A-Z");
  for (char c = 'A'; c <= 'Z'; c++) {
    clearMatrix();
    matrix.setCursor(1, 0);
    matrix.setTextColor(matrix.Color(0, 180, 180)); // cyan
    matrix.print(c);
    matrix.show();
    Serial.print("  letter: "); Serial.println(c);
    delay(600);
  }
  clearMatrix();
  matrix.show();
  delay(300);
}

#pragma once
#include <FastLED.h>
#include <FastLED_NeoMatrix.h>
#include "config.h"

// Raw FastLED pixel buffer — owned by matrix.cpp.
extern CRGB leds[LED_COUNT];

// Adafruit GFX matrix object — use directly for text, shapes, and colours.
// e.g. matrix.setCursor(0, 0); matrix.setTextColor(matrix.Color(255,0,0)); matrix.print("HI");
extern FastLED_NeoMatrix matrix;

// Call once from setup() — initialises FastLED and the matrix.
void matrixSetup();

// Pixel helpers (thin wrappers around matrix.drawPixel / matrix.fillScreen).
void setPixel(int x, int y, CRGB color);
void fillMatrix(CRGB color);
void clearMatrix();

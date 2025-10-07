// WLED-Lite: A simplified version of WLED for the Arduino IDE
//
// This sketch provides a basic, functional demonstration of addressable LEDs
// using the FastLED library. It is designed to be a lightweight starting
// point for users who prefer the Arduino IDE over PlatformIO.
//
// This "Lite" version does NOT include the web server, Wi-Fi connectivity,
// or any of the advanced features found in the full WLED project. It is
// intended to be a simple, standalone animation example.
//
// HOW TO USE:
// 1. Install the FastLED library from the Arduino Library Manager.
//    (Sketch -> Include Library -> Manage Libraries... -> search for "FastLED")
// 2. Modify the configuration settings in the "CONFIGURATION" section below.
// 3. Upload the sketch to your ESP8266 or ESP32 board.
//

#include <FastLED.h>

// =========================================================================
//
//                             CONFIGURATION
//
// =========================================================================

// -- LED & Strip Settings --
#define NUM_LEDS      30  // The number of LEDs in your strip
#define LED_PIN       2   // The data pin for your LED strip (e.g., GPIO2 on ESP8266/ESP32)
#define COLOR_ORDER   GRB // The color order of your LED strip (e.g., GRB, RGB, etc.)
#define CHIPSET       WS2812B // The chipset of your LED strip (e.g., WS2812B, SK6812, etc.)

// -- Animation Settings --
#define BRIGHTNESS    128 // The default brightness of the LEDs (0-255)
#define FRAMES_PER_SECOND  60 // The number of frames per second for animations

// =========================================================================
//
//                                 GLOBALS
//
// =========================================================================

CRGB leds[NUM_LEDS]; // Array to hold the color of each LED
uint8_t gHue = 0; // Global hue variable for animations

// =========================================================================
//
//                                 SETUP
//
// =========================================================================
void setup() {
  // Initialize serial communication for debugging purposes
  Serial.begin(115200);
  Serial.println(F("WLED-Lite booting up..."));

  // Initialize the FastLED library with the configured settings
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);

  // Set the initial brightness
  FastLED.setBrightness(BRIGHTNESS);

  Serial.println(F("FastLED initialized."));
}


// =========================================================================
//
//                                  LOOP
//
// =========================================================================
void loop() {
  // This is a simple rainbow animation that cycles through all the colors.
  // The `fill_rainbow` function fills the 'leds' array with a rainbow gradient.
  // - leds: The array of LEDs to fill.
  // - NUM_LEDS: The number of LEDs in the array.
  // - gHue: The starting hue of the rainbow.
  // - 7: The hue delta between each LED.
  fill_rainbow(leds, NUM_LEDS, gHue, 7);

  // Send the updated pixel data to the LED strip.
  FastLED.show();

  // Limit the frame rate to the configured value. This is a simple delay.
  // For more complex projects, non-blocking timing is recommended.
  FastLED.delay(1000 / FRAMES_PER_SECOND);

  // Increment the global hue value for the next frame, which makes the
  // rainbow appear to move. The EVERY_N_MILLISECONDS macro is a non-blocking
  // way to update the hue at a consistent rate.
  EVERY_N_MILLISECONDS(20) { gHue++; }
}
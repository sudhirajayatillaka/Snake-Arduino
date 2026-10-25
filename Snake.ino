#include <FastLED.h>
#define LED_PIN 3
#define MATRIX_HEIGHT 8
#define MATRIX_WIDTH 8  
#define NUM_LEDS MATRIX_HEIGHT*MATRIX_WIDTH
CRGB leds[NUM_LEDS];

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN>(leds, NUM_LEDS);
}

void loop() {
  // put your main code here, to run repeatedly:

}

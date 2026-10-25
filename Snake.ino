#include <FastLED.h>

#define LED_PIN 3
#define MATRIX_HEIGHT 8
#define MATRIX_WIDTH 8  
#define NUM_LEDS MATRIX_HEIGHT*MATRIX_WIDTH

#define XIN_PIN A0
#define YIN_PIN A1
#define LEFT_THRESH 250
#define RIGHT_THRESH 750
#define FRONT_THRESH 750
#define BACK_THRESH 250

CRGB leds[NUM_LEDS];

char readDirection(){

  int XIN_Val = analogRead(XIN_PIN);
  int YIN_Val = analogRead(YIN_PIN);
  
  if (XIN_Val < LEFT_THRESH) {
    return 'L';
  } else if (XIN_Val > RIGHT_THRESH) {
    return 'R';
  } else if (YIN_Val < BACK_THRESH) {
    return 'B';
  } else if (YIN_Val > FRONT_THRESH) {
    return 'F';
  } else {
    return 'S';
  }
  
}

void setup() {
  Serial.begin(9600);

  FastLED.addLeds<WS2812B, LED_PIN>(leds, NUM_LEDS);
  
  pinMode(XIN_PIN,INPUT);
  pinMode(YIN_PIN,INPUT);

}

void loop() {
  
}

/*
Coordinate System : 

0,0 1,0 2,0 3,0 4,0 5,0 6,0 7,0 ...
1,0
2,0
3,0
4,0
5,0
6,0
7,0
.
:

*/


#include <FastLED.h>

#define LED_PIN 3
#define MATRIX_HEIGHT 8
#define MATRIX_WIDTH 8
#define BRIGHTNESS 25
#define NUM_LEDS MATRIX_HEIGHT* MATRIX_WIDTH

#define XIN_PIN A0
#define YIN_PIN A1
#define LEFT_THRESH 250
#define RIGHT_THRESH 750
#define FRONT_THRESH 750
#define BACK_THRESH 250

#define RANDOM_SEED_PIN A2

CRGB leds[NUM_LEDS];

int snake_body[MATRIX_HEIGHT * MATRIX_WIDTH];
int snake_length;
char snake_last_direction;

struct Coordinate {
  byte x;
  byte y;
};

Coordinate valToCoordinate(int val) {

  Coordinate pos;
  pos.x = val % MATRIX_WIDTH;
  pos.y = val / MATRIX_WIDTH;
  return pos;
}

int coordinateToVal(Coordinate pos) {

  int val = pos.x + pos.y * MATRIX_WIDTH;
  return val;
}

char readDirection() {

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

void printSnake() {

  Serial.print("|");
  for (int i = 0; i < snake_length; i++) {
    Serial.print(snake_body[i]);
    Serial.print("|");
  }
  Serial.println("");
}

void initSnake() {

  snake_length = 1;
  Coordinate start_pos;

  start_pos.x = random(2, MATRIX_WIDTH - 2);
  start_pos.y = random(2, MATRIX_HEIGHT - 2);

  snake_body[0] = coordinateToVal(start_pos);
  switch (random(4)) {
    case 0:
      snake_last_direction = 'F';
      break;
    case 1:
      snake_last_direction = 'B';
      break;
    case 2:
      snake_last_direction = 'L';
      break;
    case 3:
      snake_last_direction = 'R';
      break;
  }

  printSnake();
  Serial.println(snake_last_direction);
}

void displaySnake() {

  for (int i = 0; i < snake_length; i++) {
    leds[snake_body[i]] = CRGB::Green;
  }

  FastLED.show();
}

void setup() {
  Serial.begin(9600);

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear();

  pinMode(XIN_PIN, INPUT);
  pinMode(YIN_PIN, INPUT);
  pinMode(RANDOM_SEED_PIN, INPUT);

  randomSeed(analogRead(RANDOM_SEED_PIN));

  initSnake();
  displaySnake();
}

void loop() {
}

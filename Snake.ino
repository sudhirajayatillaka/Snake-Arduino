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
#define BRIGHTNESS 10
#define NUM_LEDS MATRIX_HEIGHT* MATRIX_WIDTH

#define XIN_PIN A0
#define YIN_PIN A1
#define LEFT_THRESH 250
#define RIGHT_THRESH 750
#define FRONT_THRESH 750
#define BACK_THRESH 250

#define RANDOM_SEED_PIN A2

#define RESTART_PIN 7

CRGB leds[NUM_LEDS];

int snake_body[MATRIX_HEIGHT * MATRIX_WIDTH];
int snake_length;
char snake_last_direction;

int apple_pos_val;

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
    snake_last_direction = 'L';
    return 'L';
  } else if (XIN_Val > RIGHT_THRESH) {
    snake_last_direction = 'R';
    return 'R';
  } else if (YIN_Val < BACK_THRESH) {
    snake_last_direction = 'B';
    return 'B';
  } else if (YIN_Val > FRONT_THRESH) {
    snake_last_direction = 'F';
    return 'F';
  } else {
    return snake_last_direction;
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

void newApple() {

  bool apple_set = false;

  while (!apple_set) {
    apple_pos_val = random(64);
    for (int i = 0; i < snake_length; i++) {
      apple_set = true;
      if (snake_body[i] == apple_pos_val) {
        apple_set = false;
        break;
      }
    }
  }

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

  bool apple_set = false;

  newApple();

  printSnake();

}

void display() {

  for (int i = 0; i < snake_length; i++) {
    leds[snake_body[i]] = CRGB::Green;
  }

  leds[apple_pos_val] = CRGB::Red;

  FastLED.show();
}

bool updateSnake() {

  Coordinate head_pos = valToCoordinate(snake_body[0]);

  switch (readDirection()) {
    case 'F':
      head_pos.y--;
      break;
    case 'B':
      head_pos.y++;
      break;
    case 'L':
      head_pos.x--;
      break;
    case 'R':
      head_pos.x++;
      break;
  }

  if (head_pos.x < 0 || head_pos.x >= MATRIX_WIDTH || head_pos.y < 0 || head_pos.y >= MATRIX_HEIGHT) {
    return false;
  }
  
  int head_pos_val = coordinateToVal(head_pos);

  for (int i = 0; i < snake_length; i++) {
    if (snake_body[i] == head_pos_val) {
      return false;
    }
  }

  if (head_pos_val == apple_pos_val) {
    snake_length++;
    newApple();
  }

  for (int i = snake_length; i > 0; i--) {
    snake_body[i] = snake_body[i-1];
  }
  snake_body[0] = head_pos_val;
  printSnake();
  return true;
}

void setup() {

  Serial.begin(9600);

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear();

  pinMode(XIN_PIN, INPUT);
  pinMode(YIN_PIN, INPUT);
  pinMode(RANDOM_SEED_PIN, INPUT);
  pinMode(RESTART_PIN, INPUT_PULLUP);

  randomSeed(analogRead(RANDOM_SEED_PIN));

  initSnake();
  display();
  delay(100);

}

void loop() {

  FastLED.clear();

  if (updateSnake()) {
    display();
    delay(500);
  } else {
    while (digitalRead(RESTART_PIN)) {
    }
    delay(1000);
    FastLED.clear();
    fill_rainbow(leds, snake_length, 0, 255/snake_length);
    FastLED.show();
    while (digitalRead(RESTART_PIN)) {
    }
    FastLED.clear();
    initSnake();
    display();
    delay(1000);
  }


}

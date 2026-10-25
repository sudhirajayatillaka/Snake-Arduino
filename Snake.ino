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
#define NUM_LEDS MATRIX_HEIGHT*MATRIX_WIDTH

#define XIN_PIN A0
#define YIN_PIN A1
#define LEFT_THRESH 250
#define RIGHT_THRESH 750
#define FRONT_THRESH 750
#define BACK_THRESH 250

CRGB leds[NUM_LEDS];

int snake_body[MATRIX_HEIGHT*MATRIX_WIDTH];
int snake_length = 1;
char snake_last_direction;

struct Coordinate {
  byte x;
  byte y;
};

Coordinate valToCoordinate(int val){

  Coordinate pos;
  pos.x = val%MATRIX_WIDTH;
  pos.y = val/MATRIX_WIDTH;
  return pos;

}

int coordinateToVal(Coordinate pos){

  int val = pos.x + pos.y*MATRIX_WIDTH;
  return val;

}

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



void printSnake(){
  Serial.print("|");
  for (int i = 0; i < snake_length; i++){
    Serial.print(snake_body[i]);
    Serial.print("|");
  }
  Serial.println("");
}

void setup() {
  Serial.begin(9600);

  FastLED.addLeds<WS2812B, LED_PIN>(leds, NUM_LEDS);
  
  pinMode(XIN_PIN,INPUT);
  pinMode(YIN_PIN,INPUT);

  for (int i = 0; i < 64; i++){
    Coordinate pos = valToCoordinate(i);
    Serial.print(i);
    Serial.print(" ");
    Serial.print(coordinateToVal(pos));
    Serial.print(" ");
    Serial.print(pos.x);
    Serial.print(" ");
    Serial.println(pos.y);
  }
  
}

void loop() {
  
}

# Snake on WS2812B-64

Simple Snake game running on an arduino controlled with an analog joystick and displayed on a WS2812B-64 addressable led matrix. Snake show up in green with the apples in red. Game ends both when the shake collides with itself and when it collides with the edge of the display.

## Wiring

- LED data pin -> Digital pin 3
- Joystick X axis -> Analog pin 0
- Joystick Y axis -> Analog pin 1
- Random seed  -> Analog pin 2 (Left unconnected)
- Restart button -> Digital pin 7

## Prerequisites

- `FastLED` library

## Notes

- The game checks the joystick position only when it starts updating the screen.
- After game is over the score is displayed after pressing the restart button by the no of leds that light up.
- Press restart button again to restart the game.

## Demo
![Snake game demo](./Demo.jpg)
![Snake game demo gif](./Demo.gif)
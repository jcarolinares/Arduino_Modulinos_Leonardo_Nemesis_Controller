/*
Arduino Atari Joystick Universal Controller

Created by Julián Caro Linares for Arduino INC
j.carolinares@arduino.cc
CC-BY-SA
*/

#include "Arduino_LED_Matrix.h"
#include <Modulino.h>
#include <Keyboard.h>
#include <Mouse.h>

// Atari Joystick Controller - Pin Mapping
#define ATARI_RIGHT 9
#define ATARI_LEFT 12
#define ATARI_DOWN 11
#define ATARI_UP 10
#define ATARI_FIRE 13

// Register Atari Joystick Array
bool atari_joystick_register[5] = {0,0,0,0,0}; //right, left, down, up, fire
bool mouse_mode = true;

// Objects creation
ArduinoLEDMatrix matrix;

// Local variables to convert cloud string to local char compatible with keyboard library
char button_atari_fire_char = 'w';
char button_atari_up_char = 'w';
char button_atari_right_char = 'd';
char button_atari_down_char = 's';
char button_atari_left_char = 'a';

void setup() {
  Serial.begin(115200);
  delay(500);

  // Atari Joystick Pin Configuration
  pinMode(ATARI_RIGHT, INPUT);
  pinMode(ATARI_LEFT, INPUT);
  pinMode(ATARI_DOWN, INPUT);
  pinMode(ATARI_UP, INPUT);
  pinMode(ATARI_FIRE, INPUT);

  matrix.begin();

  Keyboard.begin();
  Mouse.begin();
}

void loop() {

    // Register reading
    atari_joystick_register[0] = digitalRead(ATARI_RIGHT); 
    atari_joystick_register[1] = digitalRead(ATARI_LEFT);
    atari_joystick_register[2] = digitalRead(ATARI_DOWN);
    atari_joystick_register[3] = digitalRead(ATARI_UP);
    atari_joystick_register[4] = digitalRead(ATARI_FIRE);

    Serial.print("ATARI JOYSTICK: ");
    Serial.print(atari_joystick_register[0]);
    Serial.print(atari_joystick_register[1]);
    Serial.print(atari_joystick_register[2]);
    Serial.print(atari_joystick_register[3]);
    Serial.println(atari_joystick_register[4]);
    
  
    // while( a || b || c ) {
      
    if(!mouse_mode)
    {  
      // Right
      if(!atari_joystick_register[0]){
        Keyboard.press(button_atari_right_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_right_char);
      }
  
      // Left
      if(!atari_joystick_register[1]){
        Keyboard.press(button_atari_left_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_left_char);
      }

      // Down
      if(!atari_joystick_register[2]){
        Keyboard.press(button_atari_down_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_down_char);
      }

      // Up
      if(!atari_joystick_register[3]){
        Keyboard.press(button_atari_up_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_up_char);
      }

      // Fire
      if(!atari_joystick_register[4]){
        Keyboard.press(button_atari_fire_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_fire_char);
      }
    }
  
    else
    {

      // Fire
      if(!atari_joystick_register[4]){
        Keyboard.press(button_atari_fire_char);
        // Mouse.move(0, -10);
      } else {
        Keyboard.release(button_atari_fire_char);
      }

      // Right
      if(!atari_joystick_register[0]){
        // Keyboard.press(button_atari_fire_char);
        Mouse.move(10, 0);
      }

      // Left
      if(!atari_joystick_register[1]){
        // Keyboard.press(button_atari_fire_char);
        Mouse.move(-10, 0);
      }

      // Down
      if(!atari_joystick_register[2]){
        // Keyboard.press(button_atari_fire_char);
        Mouse.move(0, 10);
      }

      // Up
      if(!atari_joystick_register[3]){
        // Keyboard.press(button_atari_fire_char);
        Mouse.move(0, -10);
      }

  }
    // Keyboard.releaseAll();
    delay(25);
}

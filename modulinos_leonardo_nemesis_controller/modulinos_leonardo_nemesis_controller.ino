/*
  Created by Julián Caro Linares for Arduino INC
  j.carolinares@arduino.cc
  CC-BY-SA
*/

#include "Arduino_LED_Matrix.h"
#include <Modulino.h>
#include <Keyboard.h>
#include <Mouse.h>

ArduinoLEDMatrix matrix;
ModulinoButtons buttons;
ModulinoKnob knob;
ModulinoJoystick joystick;

// Local variables to convert cloud string to local char compatible with keyboard library
char button_AChar = 'a';
char button_BChar = 'w';
char button_CChar = 'd';
char knob_clockwiseChar = 'd';
char knob_counterclockwiseChar = 'a';
char knob_clickChar = ' ';
int knob_mouse_clockwise = 15;
int knob_mouse_counterclockwise = -15;

// Modulino knob variables
bool knob_mouse_mode = true;
int knob_position;
bool knob_click_flag;
int8_t direction;

// Modulino buttons variables
bool a = false;
bool b = false;
bool c = false;

void setup() {
  Serial.begin(115200);
  delay(500);

  matrix.begin();

  Modulino.begin();
  buttons.begin();
  knob.begin();
  joystick.begin();

  Keyboard.begin();
  Mouse.begin();

  buttons.setLeds(false, false, false);  
}

void loop() {
  joystick.update();

  knob_position = knob.get();
  knob_click_flag = knob.isPressed();
  direction = knob.getDirection();
    
  buttons.update();
  a = buttons.isPressed(0);    
  b = buttons.isPressed(1);
  c = buttons.isPressed(2);

  Serial.println("Joystick: ");
  Serial.print("x,y: ");
  Serial.print(joystick.getX());
  Serial.print(", ");
  Serial.println(joystick.getY());
  
    while( direction != 0 || knob_click_flag || a || b || c ) {
      
      if(a){
        Keyboard.press(button_AChar);
        // Mouse.move(0, -10);
        buttons.setLeds(true, false, false);
      } else {
        // Keyboard.release(button_AChar);
        buttons.setLeds(false, false, false);
      }
      
      if(b){
        Keyboard.press(button_BChar);
        // Mouse.move(0, 10);
        buttons.setLeds(false, true, false);
      } else {
        Keyboard.release(button_BChar);
        buttons.setLeds(false, false, false);
      }
      
      if(c){
        Keyboard.press(button_CChar);
        buttons.setLeds(false, false, true);
      } else {
        Keyboard.release(button_CChar);
        buttons.setLeds(false, false, false);
      }
      
      // Knob Update // INFO: Knob clicks and knob movements at the same time makes communication slowly being the same chip and bus
      if(knob_click_flag){
        Keyboard.press(knob_clickChar);
        buttons.setLeds(true, true, true);
      } else{
        Keyboard.release(knob_clickChar);
        buttons.setLeds(false, false, false);
      }

      // Knob control

      // Direction of the know is checked to be used as a basic joystick, so two digital directions, no analog values. 0 no input, 1 clockwise, -1 counter clockwise

      
      if(knob_mouse_mode)
      {
        if (direction == 1) { // Clockwise aka RIGHT
          Mouse.move(knob_mouse_clockwise, 0);
        } else if (direction == -1) { // Counter Clockwise aka LEFT
          Mouse.move(knob_mouse_counterclockwise, 0);
        }       
      }
      else{
        if (direction == 1) { // Clockwise aka RIGHT
          Keyboard.write(knob_clockwiseChar);
          buttons.setLeds(false, false, true);
        } else {
          Keyboard.release(knob_clockwiseChar);
          buttons.setLeds(false, false, false);
        }
        if (direction == -1) { // Counter Clockwise aka LEFT
          Keyboard.write(knob_counterclockwiseChar);
          buttons.setLeds(true, false, false);
        } else {
          Keyboard.release(knob_counterclockwiseChar);
          buttons.setLeds(false, false, false);
        }
      }

      buttons.update();
      a = buttons.isPressed(0);    
      b = buttons.isPressed(1);
      c = buttons.isPressed(2);
      direction = knob.getDirection();
      knob_click_flag = knob.isPressed();
    }
    Keyboard.releaseAll();
}

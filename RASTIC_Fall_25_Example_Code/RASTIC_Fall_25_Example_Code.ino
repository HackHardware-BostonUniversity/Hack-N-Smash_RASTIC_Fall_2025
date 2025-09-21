// by Dakota Winslow and Justin Nascimento
// For RASTICxHachHardware Spring 2025

/*
This example firmware is to give you a starting point for your robot. 
It allows control via a simple web server. You should expand on this code
to improve the functionality of your robot, or simply ignore this and
write your own code from scratch.

The pin definitions below are for the QA009 ESP32 Max V1.0. This board 
conveniently has a pin layout that matches the Arduino Uno, allowwing the 
use of the L293D Motor Driver Shield. 

***IMPORTANT NOTE***: The ESP32 has a few pins that must not be forced
low/high during boot. Unfortunately, pin 12 is one of those pins, and it is 
mapped to pin 7 on the L293D Motor Driver Shield. Pin 7 is the enable pin of
the shift register on the shield, which is held high (off) by default. To
avoid boot issues, you must remove pin 7 from the shield and connect the the
pad to another unused pin. In this code, we use pin 4 as the new enable pin.
*/

// Load SR library
// https://github.com/Simsso/ShiftRegister74HC595
#include <ShiftRegister74HC595.h>

// SR board Pin Definitions
#define LED_BUILTIN 2

#define M1 17 //M1 PWM pin, Driver Board pin 11
#define M2 26 //M2 PWM pin, Driver Board pin 3
#define M3 13 //M3 PWM pin, Driver Board pin 6
#define M4 14 //M4 PWM pin, Driver Board pin 5

#define S1 19 //S1 PWM pin, Driver Board pin 9                                  // Might be able to use for Servo
#define S2 18 //S2 PWM pin, Driver Board pin 10                                 // Might be able to use for Servo

#define SR_DATA 23 // Serial Register data pin, Driver Board pin 8
#define SR_CLK 25 // Serial Register clock pin, Driver Board pin 4
#define SR_LTCH 16 // Serial Register Latch Pin, Driver Board pin 12
#define SR_EN 4 // Serial Register Enable, Driver Board pin 7
// ^ the SR_EN pin is moved from pin 12 to pin 4 to avoid ESP32 boot issues

// If DC motor is wired so it is moving reverse, set motor to true to fix with software
#define M1_REV false // set to true to reverse M1 direction
#define M2_REV false // set to true to reverse M2 direction
#define M3_REV false // set to true to reverse M3 direction
#define M4_REV false // set to true to reverse M4 direction

// DC Motor Direction 
#define OFF 0b00  
#define FWD 0b01 
#define REV 0b10

#define MOVESPEED 130 // default speed for movements

ShiftRegister74HC595<1> SR(SR_DATA, SR_CLK, SR_LTCH); // Initialize Serial Register on Driver Board (Data, Clock, Latch)

uint8_t motor_state = 0x00; // bitstring that defines the behavior of each motor driver via the Serial Register


// Sets M1 to spin
void setM1(uint8_t speed, uint8_t dir)
// sets the speed and direction of a motor, given by the pin number of that motor.
{
  if (M1_REV) dir = ~dir; // Swaps FWD and REV if motor turns the wrong way
  // Clear bits 2 and 3 in SR_state
  motor_state &= ~(0b00001100); // Mask to clear bits 2 and 3
  // Set bits 2 and 3 with the value of dir
  motor_state |= (dir << 2);    // Shift dir to align with bits 2 and 3, then OR
  // create temporary const for the SR
  const uint8_t tmp = (motor_state);
  // Update the SR
  SR.setAll(&tmp);
  // set the speed
  analogWrite(M1, speed);
}

// Sets M2 to spin
void setM2(uint8_t speed, uint8_t dir)
// sets the speed and direction of a motor, given by the pin number of that motor.
{
  if (M2_REV) dir = ~dir; // Swaps FWD and REV if motor turns the wrong way
  // Clear bits 1 and 4 in SR_state
  motor_state &= ~(0b00010010); 
  // Set bit 1 
  motor_state |= (dir & 0b10);
  // Set bit 4
  motor_state |= (dir & 0b01) << 4; // Shift left 4
  // create temporary const for the SR
  const uint8_t tmp = (motor_state);
  // Update the SR
  SR.setAll(&tmp);
  // set the speed
  analogWrite(M2, speed);
}

// Sets M3 to spin
void setM3(uint8_t speed, uint8_t dir)
// sets the speed and direction of a motor, given by the pin number of that motor.
{
  if (M3_REV) dir = ~dir; // Swaps FWD and REV if motor turns the wrong way
  // Clear bits 7 and 5 in SR_state
  motor_state &= ~(0b10100000);
  // Set bit 5
  motor_state |= (dir & 0b10) << 4;
  // Set bit 7
  motor_state |= (dir & 0b01) << 7; 
  // create temporary const for the SR
  const uint8_t tmp = (motor_state);
  // Update the SR
  SR.setAll(&tmp);
  // set the speed
  analogWrite(M3, speed);
}

// Sets M4 to spin
void setM4(uint8_t speed, uint8_t dir)
// sets the speed and direction of a motor, given by the pin number of that motor.
{
  if (M4_REV) dir = ~dir; // Swaps FWD and REV if motor turns the wrong way
  // Clear bits 0 and 6 in SR_state
  motor_state &= ~(0b01000001);
  // Set bit 6
  motor_state |= (dir & 0b10) << 5;
  // Set bit 0
  motor_state |= (dir & 0b01); 
  // create temporary const for the SR
  const uint8_t tmp = (motor_state);
  // Update the SR
  SR.setAll(&tmp);
  // set the speed
  analogWrite(M4, speed);
}


// Motion Functions
void MoveLeft(uint8_t speed){ 
  setM1(speed, FWD);
  setM2(speed, REV);
  setM3(speed, FWD);
  setM4(speed, REV);
  return;
}
void MoveRight(uint8_t speed){
  setM1(speed, REV);
  setM2(speed, FWD);
  setM3(speed, REV);
  setM4(speed, FWD);
  return;
}
void MoveForward(uint8_t speed){
  setM1(speed, FWD);
  setM2(speed, FWD);
  setM3(speed, FWD);
  setM4(speed, FWD);
  return;
}
void MoveBackward(uint8_t speed){
  setM1(speed, REV);
  setM2(speed, REV);
  setM3(speed, REV);
  setM4(speed, REV);
  return;
}
void RotateLeft(uint8_t speed){
  setM1(speed, REV);
  setM2(speed, FWD);
  setM3(speed, FWD);
  setM4(speed, REV);
  return;
}
void RotateRight(uint8_t speed){
  setM1(speed, FWD);
  setM2(speed, REV);
  setM3(speed, REV);
  setM4(speed, FWD);
  return;
}
void Stationary(){
  setM1(0, OFF);
  setM2(0, OFF);
  setM3(0, OFF);
  setM4(0, OFF);
  return;
}

// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0; 
// Define timeout time in milliseconds (example: 2000ms = 2s)
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);
  // Sends a Hello World Debug message
  Serial.println("Starting RASTICxHackH Fall 2025 Controller...");
  
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(M3, OUTPUT);
  pinMode(M4, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(SR_DATA, OUTPUT);
  pinMode(SR_CLK, OUTPUT);
  pinMode(SR_LTCH, OUTPUT);
  pinMode(SR_EN, OUTPUT);

  const uint8_t tmp = 0;
  SR.setAll(&tmp); // Set all output pin of shift register to 0.

  digitalWrite(SR_EN, LOW); // Activate the Serial register (Active Low)
}

void loop(){
  MoveForward(MOVESPEED);
  
  delay(1000);          
  
  Stationary();

  delay(2000); 

  
}

/*
Copyright 2025 Dakota Winslow and Justin Nascimento

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

*/

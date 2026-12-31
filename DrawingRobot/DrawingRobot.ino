/*******************************************************************************
* Copyright 2016 ROBOTIS CO., LTD.
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*******************************************************************************/

#include <Dynamixel2Arduino.h>

// Please modify it to suit your hardware.
#if defined(ARDUINO_AVR_UNO) || defined(ARDUINO_AVR_MEGA2560) // When using DynamixelShield
  #include <SoftwareSerial.h>
  SoftwareSerial soft_serial(7, 8); // DYNAMIXELShield UART RX/TX
  #define DXL_SERIAL   Serial
  #define DEBUG_SERIAL soft_serial
  const int DXL_DIR_PIN = 2; // DYNAMIXEL Shield DIR PIN
#elif defined(ARDUINO_SAM_DUE) // When using DynamixelShield
  #define DXL_SERIAL   Serial
  #define DEBUG_SERIAL SerialUSB
  const int DXL_DIR_PIN = 2; // DYNAMIXEL Shield DIR PIN
#elif defined(ARDUINO_SAM_ZERO) // When using DynamixelShield
  #define DXL_SERIAL   Serial1
  #define DEBUG_SERIAL SerialUSB
  const int DXL_DIR_PIN = 2; // DYNAMIXEL Shield DIR PIN
#elif defined(ARDUINO_OpenCM904) // When using official ROBOTIS board with DXL circuit.
  #define DXL_SERIAL   Serial3 //OpenCM9.04 EXP Board's DXL port Serial. (Serial1 for the DXL port on the OpenCM 9.04 board)
  #define DEBUG_SERIAL Serial
  const int DXL_DIR_PIN = 22; //OpenCM9.04 EXP Board's DIR PIN. (28 for the DXL port on the OpenCM 9.04 board)
#elif defined(ARDUINO_OpenCR) // When using official ROBOTIS board with DXL circuit.
  // For OpenCR, there is a DXL Power Enable pin, so you must initialize and control it.
  // Reference link : https://github.com/ROBOTIS-GIT/OpenCR/blob/master/arduino/opencr_arduino/opencr/libraries/DynamixelSDK/src/dynamixel_sdk/port_handler_arduino.cpp#L78
  #define DXL_SERIAL   Serial3
  #define DEBUG_SERIAL Serial
  const int DXL_DIR_PIN = 84; // OpenCR Board's DIR PIN.
#elif defined(ARDUINO_OpenRB)  // When using OpenRB-150
  //OpenRB does not require the DIR control pin.
  #define DXL_SERIAL Serial1
  #define DEBUG_SERIAL Serial
  const int DXL_DIR_PIN = -1;
#else // Other boards when using DynamixelShield
  #define DXL_SERIAL   Serial1
  #define DEBUG_SERIAL Serial
  const int DXL_DIR_PIN = 2; // DYNAMIXEL Shield DIR PIN
#endif
 

const uint8_t ID1 = 1;
const uint8_t ID2 = 3;

const float DXL_PROTOCOL_VERSION = 2.0;

Dynamixel2Arduino dxl(DXL_SERIAL, DXL_DIR_PIN);
using namespace ControlTableItem;

float d, h, l1 = 6.6, l2 = 4.0, phi;
float theta1, theta2;

void setup() {
  DEBUG_SERIAL.begin(115200);
  while (!DEBUG_SERIAL);

  dxl.begin(1000000);
  dxl.setPortProtocolVersion(DXL_PROTOCOL_VERSION);

  dxl.ping(ID1);
  dxl.ping(ID2);

  dxl.torqueOff(ID1);
  dxl.setOperatingMode(ID1, OP_POSITION);
  dxl.torqueOn(ID1);

  dxl.torqueOff(ID2);
  dxl.setOperatingMode(ID2, OP_POSITION);
  dxl.torqueOn(ID2);

  dxl.setGoalPosition(ID1, 0, UNIT_DEGREE);
  dxl.setGoalPosition(ID2, 0, UNIT_DEGREE);

  dxl.writeControlTableItem(PROFILE_VELOCITY, ID1, 50);
  dxl.writeControlTableItem(PROFILE_VELOCITY, ID2, 50);
}

void go(float x, float y) {
  float d = sqrt(x * x + y * y);

  if (d > l1 + l2) {
    DEBUG_SERIAL.println("Target out of reach");
    return;
  }

  float theta2cos = (d * d - l1 * l1 - l2 * l2) / -(2 * l1 * l2);
  DEBUG_SERIAL.println(theta2cos);
  double safeInput = max(-1.0, min(1.0, theta2cos));
  double theta2 = acos(safeInput);  // radians
  DEBUG_SERIAL.println(theta2);
  float theta1cos = (l2 * l2 - (x * x + y * y) - l1 * l1) / -(2 * l1 * d);
  double safeInput2 = max(-1.0, min(1.0, theta1cos));
  float theta1 = acos(safeInput2);  // radians
  DEBUG_SERIAL.println(theta1);
  float theta15 = acos(y / d);
  DEBUG_SERIAL.println(theta15);
  

  float theta2OG = PI - theta2;
  float theta1OG = PI/2 - theta1 - theta15; // radians
  // DEBUG_SERIAL.println(theta1);

  // Convert to degrees
  float theta1_deg = theta1OG * 180.0 / PI;
  float theta2_deg = theta2OG * 180.0 / PI;
  // DEBUG_SERIAL.println(theta1_deg);
  //DEBUG_SERIAL.println(theta2_deg);
  dxl.setGoalPosition(ID1, theta1_deg+60, UNIT_DEGREE);
  DEBUG_SERIAL.println(theta1_deg+60);
  dxl.setGoalPosition(ID2, -theta2_deg+150, UNIT_DEGREE);
  DEBUG_SERIAL.println(theta2_deg+150);

}

void hand() {
  const int l = 55;
  float x[l] = {
    3.5833, 3.5, 3.75,  4.1667, 4.25, 4.25, 4.5833, 4.5833, 4.5833, 4.5833, 4.9167, 5.25, 5.3333, 5.3333,  5.4167, 5.4167, 5.6667, 5.75, 5.75, 5.6667, 5.9167, 6.25, 6.5833, 6.5833, 6.5833,  6.5833, 6.5833, 6.8333, 6.9167, 7.0, 7.0, 7.25, 7.6667, 7.6667, 7.75, 7.75, 7.75,  7.75, 8.1667, 8.5, 9.0, 9.3333, 9.0, 8.5, 8.0, 7.5, 6.8333, 6.0833, 5.1667, 4.5833,  4.0833, 3.6667, 3.5833, 3.5, 3.5833
  };

  float y[l] = {
    6.5, 4.1667, 3.9167, 3.9167,  4.5, 5.9167, 5.8333, 4.9167, 3.5, 2.9167, 2.5833, 2.5833, 2.8333, 3.3333, 5.25,  5.75, 5.6667, 4.9167, 3.9167, 2.5833, 2.1667, 2.25, 2.3333, 2.9167, 3.9167, 5.0,  5.5, 5.5833, 4.5833, 3.6667, 3.1667, 2.8333, 2.9167, 3.5, 4.5833, 5.3333, 6.0833,  7.1667, 6.5833, 5.9167, 5.8333, 6.1667, 6.6667, 8.0, 8.9167, 9.4167, 9.75, 9.8333,  9.8333, 9.5, 9.0, 8.3333, 7.5833, 6.9167, 6.5
  };

  for(int i=0;i<l;i+=1){
    go(x[i],y[i]);  
    delay(80);
  }
}

void loop() {
  // go(0.0, 0.0);
  // delay(1000);
  hand();
  delay(10000);
}

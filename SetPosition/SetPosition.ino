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

Dynamixel2Arduino dxl(DXL_SERIAL, DXL_DIR_PIN);

float angle1 = 0;
float angle2 = 0;

void setup() {
  DEBUG_SERIAL.begin(115200);
  while (!DEBUG_SERIAL);

  dxl.begin(1000000);
  dxl.setPortProtocolVersion(2.0);

  dxl.ping(ID1);
  dxl.ping(ID2);

  dxl.torqueOff(ID1);
  dxl.setOperatingMode(ID1, OP_POSITION);
  dxl.torqueOn(ID1);

  dxl.torqueOff(ID2);
  dxl.setOperatingMode(ID2, OP_POSITION);
  dxl.torqueOn(ID2);


  DEBUG_SERIAL.println("Calibration Mode");
  DEBUG_SERIAL.println("Use commands like: A90 (sets ID1 to 90°), B45 (sets ID2 to 45°)");
  DEBUG_SERIAL.println("Example: type A0 then press enter to move shoulder to 0°");
}

void loop() {
  if (DEBUG_SERIAL.available()) {
    String input = DEBUG_SERIAL.readStringUntil('\n');
    input.trim();

    if (input.length() >= 2) {
      char servo = input.charAt(0);
      float angle = input.substring(1).toFloat();

      if (servo == 'A') {
        angle1 = angle;
        dxl.setGoalPosition(ID1, angle1, UNIT_DEGREE);
        DEBUG_SERIAL.print("Moved ID1 to ");
        DEBUG_SERIAL.println(angle1);
      } else if (servo == 'B') {
        angle2 = angle;
        dxl.setGoalPosition(ID2, angle2, UNIT_DEGREE);
        DEBUG_SERIAL.print("Moved ID2 to ");
        DEBUG_SERIAL.println(angle2);
      } else {
        DEBUG_SERIAL.println("Invalid command. Use A[number] or B[number]");
      }
    }
  }
}


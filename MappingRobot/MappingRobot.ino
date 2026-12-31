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
#include <DynamixelShield.h>
#include <Wire.h>
#include <math.h>
#include <SparkFun_VCNL4040_Arduino_Library.h>
VCNL4040 proximitySensor;

const uint8_t DXL_IDS[4] = {1, 2, 3, 4}; // Motor IDs
const float DXL_PROTOCOL_VERSION = 2.0;

Dynamixel2Arduino dxl(DXL_SERIAL, DXL_DIR_PIN);

// This namespace is required to use Control table item names
using namespace ControlTableItem;

unsigned int curr_status = 0;
unsigned int prev_status = 0;
unsigned int ambientReading = 0;
unsigned int threshold = 1800;
float n_rotation = 0;
float circum = 40.0 * PI;
float distance;

// Timing for loops
unsigned long previousSensorMillis = 0;
const unsigned long sensorInterval = 50; // 50ms loop
unsigned long previousMotorMillis = 0;
int motorStage = 0;

unsigned long startTime = 0;

void setup() {
  DXL_SERIAL.begin(115200);
  dxl.begin(1000000);
  dxl.setPortProtocolVersion(DXL_PROTOCOL_VERSION);

  for (int i = 0; i < 4; i++) {
    dxl.ping(DXL_IDS[i]);
    dxl.torqueOff(DXL_IDS[i]);
    dxl.setOperatingMode(DXL_IDS[i], OP_VELOCITY);
    dxl.torqueOn(DXL_IDS[i]);
  }

  Wire.begin(); //Join i2c bus

  if (proximitySensor.begin() == false)
    {
    Serial.println("Device not found. Please check wiring.");
      while (1); //Freeze!
    }

  startTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // ---------------- SENSOR LOOP ----------------
  if (currentMillis - previousSensorMillis >= sensorInterval) {
    previousSensorMillis = currentMillis;
    
    unsigned int proxValue = proximitySensor.getProximity(); 
    curr_status = (proxValue > threshold) ? 1 : 0;

    if (curr_status != prev_status && curr_status == 0) {
      n_rotation += 0.5;
    }

    prev_status = curr_status;
    distance = n_rotation * circum;

    // Serial.print("Status: "); Serial.println(curr_status);
    // Serial.print("Rotation #: "); Serial.println(n_rotation);
    Serial.print("Distance: "); Serial.println(distance);

    float elapsedTime = (currentMillis - startTime) / 1000.0; // seconds
    Serial.print("Time since start: ");
    Serial.print(elapsedTime);
    Serial.println(" sec");
  }

  // ---------------- MOTOR LOOP ----------------
  if (currentMillis - previousMotorMillis >= 100) {
    switch (motorStage) {
      case 0:
        dxl.setGoalVelocity(1, 410);
        dxl.setGoalVelocity(2, 1325);
        dxl.setGoalVelocity(3, 1325);
        dxl.setGoalVelocity(4, 410);
        previousMotorMillis = currentMillis;
        motorStage++;
        break;
      case 1:
        if (currentMillis - previousMotorMillis >= 4000) {
          dxl.setGoalVelocity(1, 1000);
          dxl.setGoalVelocity(2, 1000);
          dxl.setGoalVelocity(3, 1000);
          dxl.setGoalVelocity(4, 1000);
          previousMotorMillis = currentMillis;
          motorStage++;
        }
        break;
      case 2:
        if (currentMillis - previousMotorMillis >= 3000) {
          dxl.setGoalVelocity(1, 400);
          dxl.setGoalVelocity(2, 1425);
          dxl.setGoalVelocity(3, 1425);
          dxl.setGoalVelocity(4, 400);
          previousMotorMillis = currentMillis;
          motorStage++;
        }
        break;
      case 3:
        if (currentMillis - previousMotorMillis >= 5000) {
          dxl.setGoalVelocity(1, 170);
          dxl.setGoalVelocity(2, 1725);
          dxl.setGoalVelocity(3, 1725);
          dxl.setGoalVelocity(4, 170);
          previousMotorMillis = currentMillis;
          motorStage++;
        }
        break;
      // case 4:
      //   // You can add more stages or repeat loop, etc.
      //   break;
    }
  }
}

#include <Dynamixel2Arduino.h>
#include <SparkFun_VCNL4040_Arduino_Library.h>
#include <Wire.h>

// Serial and board setup for OpenRB-150
#define DXL_SERIAL Serial1
#define DEBUG_SERIAL Serial
const int DXL_DIR_PIN = -1;

Dynamixel2Arduino dxl(DXL_SERIAL, DXL_DIR_PIN);
VCNL4040 proximitySensor;

using namespace ControlTableItem;

// Protocol and motor info
const float DXL_PROTOCOL_VERSION = 2.0;
const uint8_t MOTOR_IDS[] = {1, 2, 3, 4, 5, 6, 7, 8};
const int NUM_MOTORS = sizeof(MOTOR_IDS);

// Speed settings
const int CW_SPEED = 400;
const int CCW_SPEED = 1440;

// Sensor settings
const unsigned int threshold = 1840;
unsigned int prev_status = 0;
unsigned int curr_status = 0;

// Setup motors
void initMotors() {
  for (int i = 0; i < NUM_MOTORS; i++) {
    uint8_t id = MOTOR_IDS[i];
    DEBUG_SERIAL.print("Pinging motor ID ");
    DEBUG_SERIAL.print(id);

    if (dxl.ping(id)) {
      DEBUG_SERIAL.println(" Found");
      dxl.torqueOff(id);
      dxl.setOperatingMode(id, OP_VELOCITY);
      dxl.torqueOn(id);
    } else {
      DEBUG_SERIAL.println(" Not Found");
    }
  }
}

// Set velocity for always-on motors (1–4)
void driveBaseMotors() {
  dxl.setGoalVelocity(1, CW_SPEED);
  dxl.setGoalVelocity(2, CCW_SPEED);
  dxl.setGoalVelocity(3, CW_SPEED);
  dxl.setGoalVelocity(4, CCW_SPEED);
}

// Sensor logic and motors 5–8 control
void handleSensorLogic() {
  unsigned int threshold = 15;
  unsigned int proxValue = proximitySensor.getProximity();
    DEBUG_SERIAL.println(proxValue);
  if (proxValue > threshold) {
  //Set arms to initial extended position
  dxl.setGoalVelocity(5, 1800);
  delay(1000); // Wait for 5 seconds
  dxl.setGoalVelocity(6, 800);
  // Pushing shorter arm towards the ground
  dxl.setGoalVelocity(5, 1840);
  DEBUG_SERIAL.println("velocity for 5 is set");
  //Pushing longer arm towards the rear of the bot in order to lift
  dxl.setGoalVelocity(6, CCW_SPEED); 
  delay(5000); // Wait for 2 seconds
  //Running the wheels at the end of the arms to push and climb
  dxl.setGoalVelocity(7, 1800);
  dxl.setGoalVelocity(8, 800);
  delay(2000); // Wait for 2 seconds

  // retracting longer arm back to ready for arms to reser
  dxl.setGoalVelocity(6, 1000);
  delay(5000); // Wait for 2 seconds

  dxl.setGoalVelocity(6, 1240);
  delay(3000);
    // Reseting arms to origional position
  dxl.setGoalVelocity(5, 400);
  delay(5000);
  dxl.setGoalVelocity(6, 800);
  delay(2000);
  //Stopping the wheels at the end of the arms to reduce uneccessary power load
  dxl.setGoalVelocity(7, 0);
  dxl.setGoalVelocity(8, 0);
  }  

  prev_status = curr_status;
}

void setup() {
  DEBUG_SERIAL.begin(115200);
  while (!DEBUG_SERIAL);

  DEBUG_SERIAL.println(" Setting up Dynamixel...");
  dxl.begin(1000000);
  dxl.setPortProtocolVersion(DXL_PROTOCOL_VERSION);

  initMotors();

  DEBUG_SERIAL.println("Setting up VCNL4040...");
  Wire.begin();
  if (!proximitySensor.begin()) {
    DEBUG_SERIAL.println(" VCNL4040 sensor not found. Check wiring.");
    while (1); // halt
  }

  driveBaseMotors();
  DEBUG_SERIAL.println("Setup complete.");
}

void loop() {
  handleSensorLogic();
  delay(50); // Sensor polling interval
}

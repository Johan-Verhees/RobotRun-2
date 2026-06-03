#include "line.h"
#include <Pololu3piPlus32U4.h>
#include <Arduino.h>
using namespace Pololu3piPlus32U4;
extern LineSensors lineSensors;
extern Motors motors;

extern ButtonC buttonC;

uint16_t sensorValues[5];
bool useEmitters = true;

uint16_t getSensorValue(int index) {
    return sensorValues[index];
}

void ReadIR() {
  static uint16_t lastSampleTime = 0;

  if ((uint16_t)(millis() - lastSampleTime) >= 10)
  {
    lastSampleTime = millis();

    lineSensors.read(sensorValues, useEmitters ? LineSensorsReadMode::On : LineSensorsReadMode::Off);

    char buffer[80];
    sprintf(buffer, "%4d %4d %4d %4d %4d %c\n",
      sensorValues[0],
      sensorValues[1],
      sensorValues[2],
      sensorValues[3],
      sensorValues[4],
      useEmitters ? 'E' : 'e'
    );
  //  Serial.print(buffer);
  }

  if (buttonC.getSingleDebouncedPress())
  {
    useEmitters = !useEmitters;
    Serial.println(useEmitters);
  }
}
const int motorSpeed = 60;  // how fast the motor may spin
void followLine()
{
    ReadIR();
    lineSensors.readCalibrated(sensorValues);

//  const int tolerance = 10;    // how much deviation between IR sensors 1 and 3 is allowed before the robot begins to turn
    // if (abs((int)sensorValues[1] - (int)sensorValues[3]) <= tolerance)
    // { 
    //     motors.setSpeeds(motorSpeed, motorSpeed);      // rechtdoor
    // }
    // else if (sensorValues[1] > sensorValues[3])
    // {
    //     motors.setSpeeds(motorSpeed, -motorSpeed);     // draai rechts
    // }
    // else if(sensorValues[1] < sensorValues[3])
    // {
    //     motors.setSpeeds(-motorSpeed, motorSpeed);     // draai links
    // }

    // PID:

  float Kp = 4; // constant for P

  int error = (int)sensorValues[3] - (int)sensorValues[1];
  int correction = Kp * error;

  // motors.setSpeeds(
  //   motorSpeed - correction,
  //   motorSpeed + correction
  // );

 // chat gebrabbel

  int leftSpeed  = motorSpeed + correction;
int rightSpeed = motorSpeed - correction;

Serial.print("E=");
Serial.print(error);
Serial.print(" C=");
Serial.print(correction);
Serial.print(" L=");
Serial.print(leftSpeed);
Serial.print(" R=");
Serial.println(rightSpeed);

 motors.setSpeeds(leftSpeed, rightSpeed);
}
#include <Arduino.h>
#include <menu.h>
#include <line.h>
#include <motors.h>
#include <line.h>
#include <Pololu3piPlus32U4.h>
#include <Pololu3piPlus32U4LineSensors.h>

bool go = 0;

using namespace Pololu3piPlus32U4;
  LineSensors lineSensors;
  Buzzer buzzer;
  extern ButtonB buttonB;
  extern Motors motors;


void setup() {
  Serial.begin(9600);
  InitMenuSystem();
  lineSensors.calibrate();
  delay(1000);
  buzzer.play("c4r8");
}


void loop() {
  if(buttonB.getSingleDebouncedPress()){
go = !go;
delay(1000);
  }
  if(go == 1){
buzzer.play("c4r8");
followLine();
  }
  else{
    motors.setSpeeds(0, 0);
  }
}

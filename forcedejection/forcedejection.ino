#include <Wire.h>
#include <Adafruit_DPS310.h>
#include <Servo.h>

/*
FOR MAKSIM:

the following are the ONLY variables you should be changing

i have moved them to the top and added descriptions for your ease of use :D
*/

// SET THIS EVERY TIME YOU USE!! (look in: weather app -> current day/time -> pressure)
// make sure the units that you are reading are in hPa (hecto pascals)
const float beginningAltitudeHPa = 1006;

// actuates the forced ejection servo after THIS many FEET of altitude change
const float relativeEjectionHeightFt = 2.0;

// DO NOT CHANGE ANYTHING PAST THIS POINT!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// -----------------------------------------------------------------------------------------

Adafruit_DPS310 dps;
Servo servo;

// actual constants
const float mToFt = 3.28084;

// configurables
const int servoDataPin = 4;

const int idleDegrees = 4;
const int actuationDegrees = 18;

float beginningAltitudeM;
float beginningAltitudeFt;

TwoWire i2cWire(D16, D17);

void setup() {
  servo.attach(servoDataPin);

  // i2cWire.begin();

  Serial.begin(115200);
  Serial.println("\ninit");

  Serial.println("DPS310");

  if (!dps.begin_I2C((uint8_t)DPS310_I2CADDR_DEFAULT, &i2cWire)) {
    Serial.println("Failed to find DPS");
    while (1)
      yield();
  }
  Serial.println("DPS OK!");

  beginningAltitudeM = dps.readAltitude(beginningAltitudeHPa);
  beginningAltitudeFt = beginningAltitudeM * mToFt;
}

void loop() {
  servo.write(idleDegrees);

  float altitudeM = dps.readAltitude(beginningAltitudeHPa);
  float altitudeFt = altitudeM * mToFt;

  float deltaAltitudeFt = altitudeFt - beginningAltitudeFt;

  if (deltaAltitudeFt > relativeEjectionHeightFt)
    while (true)
      servo.write(actuationDegrees);

  Serial.print("Altitude: ");
  Serial.print(altitudeFt);
  Serial.println("ft\n");

  Serial.print("Delta Altitude: ");
  Serial.print(deltaAltitudeFt);
  Serial.println("ft\n");

  Serial.println();
}

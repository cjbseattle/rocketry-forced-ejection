#include <Adafruit_DPS310.h>
#include <Servo.h>

Adafruit_DPS310 dps;
Servo servo;

const bool test = false;

const float mToFt = 3.28084;

const float relativeEjectionHeightFt = 2.0;

const int idleDegrees = 5;
const int actuationDegrees = 28;

const float beginningAltitudeHPa = 1006;
float beginningAltitudeM;
float beginningAltitudeFt;

void setup() {
  servo.attach(3);

  Serial.begin(9600);
  Serial.println("init");

  Serial.println("DPS310");

  if (!dps.begin_I2C()) {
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

  if (test) {
    delay(500);
    servo.write(actuationDegrees);
    delay(500);
  } else {
    if (deltaAltitudeFt > relativeEjectionHeightFt)
      while (true)
        servo.write(actuationDegrees);
  }

  Serial.print("Altitude: ");
  Serial.print(altitudeFt);
  Serial.println("ft\n");

  Serial.print("Delta Altitude: ");
  Serial.print(deltaAltitudeFt);
  Serial.println("ft\n");

  Serial.println();
  // for (int pos = 0; pos <= 90; pos += 1) { // goes from 0 degrees to 180 degrees
  //   // in steps of 1 degree
  //   servo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15 ms for the servo to reach the position
  // }
  // for (int pos = 90; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
  //   servo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15 ms for the servo to reach the position
  // }
}

# rocketry-forced-ejection

*code for forced ejection SO THAT IF MY LAPTOP DIES AGAIN WE CAN ACCESS THIS!!!!!!!!*

## dependencies (see below for installation instructions):
- Adafruit_DPS310 (and its own dependencies)
- Servo
- Wire


### installation instructions:
1. install the [DPS310 library](https://learn.adafruit.com/adafruit-dps310-precision-barometric-pressure-sensor/arduino#library-installation-3054878) to your system

2. install the sparkfun artemis thing plus bootloader, board manager, and libraries using [this tutorial](https://learn.sparkfun.com/tutorials/artemis-development-with-arduino#arduino-installation) 

## user instructions

every time this is used, `beginningAltitudeHPa` must be calibrated to the current hPa reading (check apple weather)

configure `relativeEjectionHeightFt` to your liking :D

**make sure both `servoDataPin` and `i2cWire` are configured correctly*
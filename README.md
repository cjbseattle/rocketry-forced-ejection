# rocketry-forced-ejection

*code for forced ejection SO THAT IF MY LAPTOP DIES AGAIN WE CAN ACCESS THIS!!!!!!!!*

### library dependencies:
- Adafruit_DPS310 (and its own dependencies)
- Servo
- Wire

install the sparkfun brtemis thing plus bootloader and board manager using [this tutorial](https://learn.sparkfun.com/tutorials/artemis-development-with-arduino#arduino-installation) 

every time this is used, cosnt `beginningAltitudeHPa` must be calibrated to the current hPa reading (check apple weather)

configure `relativeEjectionHeightFt` to your liking :D

*make sure `servoDataPin` is configured correctly*
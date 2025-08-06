Bluetooth Arduino Controller for RC Car
This project implements a Bluetooth-controlled RC car using an Arduino Uno and an HC-05 Bluetooth module. The car features a custom 3D-printed robotic gearbox, steering system, and differential, all controlled via serial communication from an Android app compatible with older devices.

Features
-Control gearbox with 4 forward gears + reverse using 3 servomotors
-Steering control with smooth incremental angle changes
-DC motor simulates internal combustion engine behavior with idle and acceleration
-Bluetooth communication via HC-05 module on Arduino pins 0 and 1
-Compatible with older Android versions using a simple Remote Controller app with 10 buttons
-Safety mechanisms to prevent mechanical damage during gear shifts

Hardware:
-Arduino Uno
-HC-05 Bluetooth module
-4x MG995 servomotors
-12V DC motor with 133 RPM reducer
-L298N motor driver
-LM2596 voltage regulator
-Custom 3D-printed chassis, gearbox, differential, steering components

Software:
-Arduino sketch handles serial communication, servo control, and motor management
-Android app sends commands over Bluetooth using specific character codes

Getting Started
-Power the system with a 12V 2A battery
-Connect to the HC-05 Bluetooth device from your Android phone
-4 LED are used to give feedback of the commands ( Comm OK, Neutral, In Gear Forward, Reverse )
-Use the Remote Controller app to send commands
-Press the power button on the car to initialize (steering centers, gearbox in neutral)
-Control steering, gears, and throttle through the app buttons

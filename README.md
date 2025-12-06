# Gesture-Controlled Robotic Arm

This project implements a **gesture-controlled robotic arm** using servo
motors driven by the PCA9685 module and a stepper motor for base
rotation. The arm responds to real-time gesture commands received via
Serial communication from an external gesture device.

## 🔧 Features

-   Real-time gesture-based control
-   Smooth servo motion using PCA9685 driver
-   Stepper-based base rotation
-   Joint-wise movement functions
-   Safe startup calibration sequence
-   Configurable movement limits and speeds

## 🧩 How It Works

1.  A gesture device sends specific characters over Serial.
2.  The Arduino interprets each character.
3.  Each character maps to a specific robotic arm movement.
4.  Servo and stepper functions move each joint smoothly within safety
    limits.

## 📡 Serial Gesture Commands

  Gesture Command   Action
  ----------------- --------------------------------
  S                 Base Rotate Left
  O                 Base Rotate Right
  c                 Shoulder Forward
  C                 Shoulder Backward
  p                 Elbow Forward
  P                 Elbow Backward
  U                 Wrist 1 Backward
  G                 Wrist 1 Forward
  R                 Wrist Rotate Clockwise
  L                 Wrist Rotate Counter-Clockwise
  F                 Gripper Close
  f                 Gripper Open

## 📁 Code Overview

-   **HCPCA9685.Servo()** controls all servo joints.
-   **Stepper pulses** rotate the base motor.
-   **Limit checks** protect the arm from over-rotation.
-   **startMotors()** initializes the arm into a safe starting pose.

## 🛠 Hardware Required

-   Arduino board (Uno/Nano/ESP32)
-   PCA9685 servo driver
-   Servo motors for:
    -   Shoulder
    -   Elbow
    -   Wrist (2 axes)
    -   Gripper
-   Stepper motor + driver (ULN2003/A4988)
-   Gesture controller (e.g., IMU glove)
-   External power supply for servos

## 🚀 Setup

1.  Wire all servos to PCA9685.
2.  Connect stepper driver to digital pins 4 and 5.
3.  Upload the provided Arduino code.
4.  Connect your gesture controller via Serial/Bluetooth.
5.  Power the arm and start controlling through gestures!

## 📷 Demo

Add your demo GIFs or images here.

## 📝 License

MIT License (modify as needed).

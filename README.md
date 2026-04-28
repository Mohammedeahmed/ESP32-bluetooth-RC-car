# ESP32 Bluetooth RC Car (Xbox Controller)

## Overview
Built a Bluetooth-controlled RC car using ESP32 and an Xbox controller via Bluepad32. The system supports real-time motor control and smooth steering using PWM and servo interpolation.

This project demonstrates embedded systems design, real-time input handling, and hardware control.

---

## Features
- Xbox controller support via Bluetooth (Bluepad32)
- Real-time joystick-based control
- Forward and backward motion with variable speed
- Smooth servo steering using interpolation
- Deadzone filtering for stable control
- PWM motor speed control using ESP32

---

## Hardware
- ESP32 (DOIT DEVKIT V1)
- L298N Motor Driver
- 2 DC Motors
- MG996R Servo Motor (steering)
- External power supply (battery pack)
- Xbox Controller (Bluetooth)

---

## Software
- C++ (Arduino framework)
- Bluepad32 library
- ESP32Servo library

---

## Controller Mapping 🎮
- Left Stick (Y-axis) → Forward / Backward movement
- Right Stick (X-axis) → Steering

---

## How It Works
- The ESP32 connects to an Xbox controller using Bluetooth
- Left joystick controls motor speed with a curved acceleration profile
- Right joystick controls steering angle
- Deadzones eliminate unwanted small inputs
- Servo movement is smoothed using interpolation:
  

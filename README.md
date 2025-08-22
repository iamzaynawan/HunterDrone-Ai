# HunterDrone AI 

HunterDrone AI is my **Final Year Project**, designed to detect, track, and respond to drones in real time using **Computer Vision + Embedded Systems**.

## Features
- **YOLOv8-based drone detection** (trained on 850+ drone images)
- **Real-time tracking** with pan-tilt mechanism (2x MG996R servos + Logitech C310 camera)
- **Firing system** with laser + buzzer + gun servo
- **Patrol mode** when no drone is detected
- **Python–Arduino serial communication** for synchronized AI + hardware response

## Models
Two trained YOLOv8 models are provided for drone detection:
- `drone_detect_nano.pt` → Baseline trained model
- `drone_detect_medium.pt` → Improved version with better accuracy

## Tech Stack
- **Python** (YOLOv8, OpenCV, Serial Communication)
- **Arduino** (Servo control, buzzer, laser firing system)
- **Hardware**: 
  - 2x MG996R Servo Motors
  - Logitech C310 Webcam
  - IRF520 MOSFET for gun LEDs
  - Buzzer + LEDs
  - Arduino Uno



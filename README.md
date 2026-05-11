# 🚁 Rotating Blade Controller

![Arduino](https://img.shields.io/badge/-Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Repo Size](https://img.shields.io/github/repo-size/Sumedh-6504/Blade_Rotation_Program?style=for-the-badge)

A robust, hardware-interfaced Arduino control system for managing high-current DC motors and rotating blades via a relay module. 

<br>
<p align="center">
  <img src="image.png" alt="Rotating Blade Hardware Setup" width="700">
</p>
<br>

## 🎯 Project Objectives

1. **Demonstrate Hardware Interfacing:** Showcase the ability to safely interface a microcontroller (Arduino) with higher-power peripherals (DC Motor/Blade) using isolation techniques (Relay).
2. **Implement Reliable State Management:** Build a flawless interactive experience by employing software debouncing algorithms to filter out mechanical noise from physical push buttons.
3. **Produce Production-Ready Code:** Write clean, modular, and heavily-commented C++ code suitable for review by engineering teams and startup hirers.
4. **Ensure Safety & Efficiency:** Use internal pull-up resistors (`INPUT_PULLUP`) to minimize external component count and simplify circuit design while maintaining safe hardware states.

## 🛠️ Hardware Requirements

*   **Microcontroller:** Arduino Uno, Nano, or Mega.
*   **Actuator:** DC Motor with an attached blade.
*   **Switching Mechanism:** 1-Channel Relay Module (5V).
*   **Input:** Tactile Push Button.
*   **Power:** Independent external power supply for the motor (to prevent drawing too much current from the Arduino).

## 🔌 Circuit & Wiring Guide

| Component | Terminal | Arduino / Power | Notes |
| :--- | :--- | :--- | :--- |
| **Relay Module** | `IN` (Signal) | Digital Pin `8` | Triggers the relay logic. |
| | `VCC` | `5V` | Powers the relay logic circuit. |
| | `GND` | `GND` | |
| **Push Button** | Leg 1 | Digital Pin `2` | |
| | Leg 2 | `GND` | Completes the circuit for `INPUT_PULLUP`. |
| **DC Motor** | Positive (+) | Relay `NO` | The battery's positive goes to Relay `COM`. |
| | Negative (-) | Battery `GND` | Tie back to the external power supply ground. |

## 💻 Software Features

*   **Software Debouncing:** Uses `millis()` for non-blocking time tracking to ensure single, clean toggle events without false triggers from bouncing contacts.
*   **Serial Telemetry:** Outputs real-time logic states (`Blade turned ON` / `Blade turned OFF`) over the 9600 baud serial connection for immediate debugging and status tracking.
*   **Failsafe Initialization:** Explicitly forces the relay into a safe `LOW` state during the `setup()` routine to prevent unexpected motor spin-up on boot.

## 🚀 How to Run

1. Clone or download this project.
2. Open `blade_rotation.ino` in the Arduino IDE.
3. Wire the hardware components according to the table above.
4. Connect the Arduino to your PC and select the correct Board and COM Port.
5. Click **Upload**.
6. Open the **Serial Monitor** (set to `9600` baud) to monitor the controller logic in real-time.
7. Press the push button to safely toggle the rotating blade!

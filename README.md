# PID Balance System

A PID-controlled balance arm system developed using Arduino. The project uses a distance sensor as feedback to keep the balance arm stable by continuously adjusting the servo motor position.

---

## Project Overview

The objective of this project is to design a closed-loop control system capable of maintaining the balance arm at a desired position.

The system measures the distance using a sensor, calculates the error, and applies a PID algorithm to control the servo motor.

---

## Features

- PID Control Algorithm
- Real-time feedback
- Servo motor position control
- Arduino based implementation
- Stable balancing system

---

## Hardware

- Arduino Uno
- Servo Motor
- Distance Sensor (Laser/Ultrasonic)
- Breadboard
- Jumper Wires
- Power Supply

---

## Software

- Arduino IDE
- C++

---

## Control Algorithm

The controller continuously calculates

Error = Target Position − Measured Position

The PID controller consists of:

- Proportional (P)
- Integral (I)
- Derivative (D)

These parameters work together to minimize the error and stabilize the system.

# 🚆 Smart Railway Platform Clock & Announcement Controller

## 📖 Table of Contents

- [Project Overview](#-project-overview)
- [Objectives](#-objectives)
- [Block Diagram](#-block-diagram)
- [System Architecture](#-system-architecture)
- [Hardware Requirements](#-hardware-requirements)
- [Software Requirements](#-software-requirements)
- [Repository Structure](#-repository-structure)
- [Features](#-features)
- [Build Instructions](#-build-instructions)
- [Future Enhancements](#-future-enhancements)
- [Author](#-author)

---

## 📌 Project Overview

The Smart Railway Platform Clock & Announcement Controller is an embedded systems project developed using the LPC2148 (ARM7TDMI-S) microcontroller.

The system is designed to monitor train arrival and departure schedules using the Real-Time Clock (RTC) and display relevant train information on an LCD.

The LPC2148 continuously compares the current RTC time with the stored train schedule database and automatically updates the train status.

The system provides visual indications through LEDs and audio alerts using a buzzer to notify passengers about approaching, delayed, and on-time trains.

An external interrupt mechanism is implemented to allow authorized schedule editing and RTC updates through a keypad without restarting the system.

---

## 🎯 Objectives

- Display the current date and time obtained from the RTC on the LCD.
- Maintain multiple train arrival and departure schedules.
- Allow train schedule entry and editing using a 4×4 matrix keypad.
- Store train information in a structured database.
- Continuously compare RTC time with scheduled train timings.
- Display upcoming train information on the LCD.
- Indicate train status using LEDs (On-Time, Approaching, Delayed).
- Generate buzzer alerts for approaching trains.
- Provide authorized schedule modification through an external interrupt.
- Reduce manual intervention and improve passenger information accuracy.

---

## 🖼️ Block Diagram

![Smart Railway Platform Block Diagram](blockdaigram.png)

---

## 🏗️ System Architecture

### 1. LPC2148 ARM7 Microcontroller

- Acts as the main controller of the entire system.
- Coordinates all input and output peripherals.
- Processes train schedules and RTC information.
- Controls LCD, LEDs and buzzer operations.
- Handles external interrupt operations.

### 2. Real-Time Clock (RTC)

- Maintains the current date and time.
- Provides time information to the controller.
- Helps compare current time with scheduled train timings.
- Supports automatic train schedule monitoring.

### 3. LCD Display

- Displays the current date and time.
- Displays train number and train name.
- Shows arrival and departure timings.
- Displays platform and train status information.

### 4. 4×4 Matrix Keypad

- Allows menu navigation.
- Accepts train schedule information.
- Supports authorized editing of train details.
- Allows RTC date and time updates.

### 5. External Interrupt (EINT0)

- Handles external interrupt requests.
- Activates the authorized editing operation.
- Allows schedule and RTC modifications.
- Supports returning to normal monitoring without restarting the system.

### 6. LED Indicators

Three LEDs are used for visual train status indication:

- 🟢 Green LED: Indicates On-Time status.
- 🟡 Yellow LED: Indicates Approaching status.
- 🔴 Red LED: Indicates Delayed status.

### 7. Buzzer

- Provides audio alerts for approaching trains.
- Generates notification signals based on train arrival timing.

### 8. Train Database

- Stores multiple train records.
- Maintains train-related information.
- Provides scheduled arrival and departure timings for comparison.
- Supplies train information to the main controller.

---

## ⚙️ Hardware Requirements

| Hardware Component | Purpose |
|:---|:---|
| LPC2148 ARM7 Microcontroller | Main controller |
| LCD Display | Information display |
| 4×4 Matrix Keypad | User input |
| RTC | Real-time clock |
| LEDs | Train status indication |
| Buzzer | Audio alerts |
| Push Button | External interrupt input |

---

## 💻 Software Requirements

| Software / Technology | Purpose |
|:---|:---|
| Embedded C | Application programming |
| Keil µVision IDE | Code development and compilation |
| Flash Magic | Programming the microcontroller |
| ARM7 LPC2148 | Target microcontroller |

---

## 📂 Repository Structure

```text
Smart-Railway-Platform-Clock-Announcement-Controller/
│
├── main.c
├── menu.c
├── menu.h
│
├── lcd.c
├── lcd.h
│
├── keypad.c
├── keypad.h
│
├── rtc.c
├── rtc.h
│
├── led.c
├── led.h
│
├── buzzer.c
├── buzzer.h
│
├── external_interrupt.c
├── external_interrupt.h
│
├── train_database.c
├── train_database.h
│
├── train_info.c
├── train_info.h
│
├── types.h
├── blockdaigram.png
└── README.md
```

---

## ✨ Features

- ARM7 LPC2148: Microcontroller-based embedded application.
- RTC Integration: Real-time date and time monitoring.
- LCD Display: Displays train and platform information.
- Keypad Interface: Menu navigation and user input.
- Train Database: Manages multiple train schedules.
- External Interrupt: Supports authorized editing operations.
- LED Indication: Displays train status.
- Buzzer Alert: Provides audio notifications.
- Modular Programming: Separate source and header files for different modules.
- Automatic Monitoring: Compares current time with scheduled train timings.

---

## ▶️ Build Instructions

1. Install Keil µVision IDE.
2. Open the LPC2148 project in Keil.
3. Add all required C source and header files.
4. Configure the target microcontroller as LPC2148.
5. Configure the processor clock and peripheral settings.
6. Build the project and resolve compilation errors.
7. Connect the hardware peripherals according to the circuit connections.
8. Generate the HEX file.
9. Flash the HEX file using Flash Magic.
10. Power ON the board and test the system.

---

## 📈 Future Enhancements

- 🔊 Implement voice-based railway announcements.
- 📡 Integrate wireless communication for real-time train updates.
- 📱 Develop a mobile application for passenger notifications.
- 💾 Add non-volatile storage for train schedules.
- 🚆 Integrate real-time railway tracking information.

---

## 👤 Author

Shivamani Sattu

Electronics and Communication Engineering (ECE)

**Technologies:** Embedded C | ARM7 LPC2148 | RTC | LCD | Keypad Interfacing | UART | Interrupts


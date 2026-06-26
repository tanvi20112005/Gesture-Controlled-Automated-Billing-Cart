# Gesture-Controlled Smart Cart with Automated Billing

An Arduino-based smart shopping cart that combines **gesture-controlled navigation** with **RFID-based automated billing** to improve the shopping experience. The system enables hands-free cart navigation using wireless gesture control while automatically identifying products through RFID technology for real-time billing.

---

# Patent Information

This project is associated with the published Indian Patent:

**Gesture-Controlled Smart Cart with Automated Billing and Real-Time Item Tracking**

* **Publication No.:** IN202411093531 A1
* **Publication Date:** 12 June 2026

I am a **co-inventor** of this published Indian Patent. This repository presents a reconstructed implementation of the project based on the documented system architecture, hardware design, and functionality for educational, academic, and portfolio purposes.

---

# Project Overview

The system consists of three integrated modules:

* **RFID-Based Billing Cart** for automated product identification and billing.
* **Gesture Controller** for wireless cart navigation.
* **Receiver Unit** for controlling the motors based on transmitted gesture data.

The project aims to reduce checkout time while providing a more convenient and interactive shopping experience.

---

# Features

* Gesture-controlled cart navigation
* RFID-based automated billing
* Wireless communication using NRF24L01
* Real-time bill calculation
* LCD display for product details and total amount
* Add/remove products by rescanning RFID tags
* Low-cost Arduino-based implementation

---

# Hardware Used

## Billing Cart

* Arduino Nano
* RC522 RFID Reader
* 16×2 I2C LCD

## Gesture Controller

* Arduino Nano
* Analog Accelerometer (X and Y outputs)
* NRF24L01 Wireless Module

## Receiver Unit

* Arduino Nano
* NRF24L01 Wireless Module
* L298N Motor Driver
* TT DC Motors
* Chassis
* Battery Pack

---
## Project Images

### Prototype

![Prototype](Images/Transmitter’s%20Communication%20with%20the%20receiver%20Photo.jpg)

### Billing Circuit

![Billing Circuit](CircuitDiagrams/Billing%20Cart%20wiring%20diagram.jpg)

### Receiver Circuit

![Receiver Circuit](CircuitDiagrams/Receiver%20wiring%20diagram.jpg)

### Transmitter Circuit

![Transmitter Circuit](CircuitDiagrams/Transmitter%20wiring%20diagram.jpg)

---

# Repository Structure

```text
Gesture-Controlled-Smart-Cart
│
├── BillingCart
│   └── BillingCart.ino
├── Receiver
│   └── Receiver.ino
├── Transmitter
│   └── Transmitter.ino
├── Circuit_Diagrams
├── Images
├── Patent
│   └── Patent_Publication.pdf
├── README.md
├── LICENSE
├── libraries_required.txt
└── .gitignore
```

---

# Libraries Required

* SPI
* Wire
* MFRC522
* LiquidCrystal_I2C
* RF24

---

# Working Principle

## Billing Module

1. Scan an RFID-tagged product.
2. The RFID reader identifies the product.
3. Product details are displayed on the LCD.
4. The product is added to the bill automatically.
5. Scanning the same RFID tag again removes the product.
6. The total bill is updated in real time.

## Navigation Module

1. The gesture controller reads the X and Y axis values from the accelerometer.
2. The values are transmitted wirelessly using the NRF24L01 module.
3. The receiver interprets the received data.
4. The L298N motor driver controls the cart movement (Forward, Backward, Left, Right, or Stop).

---

# Future Improvements

* Mobile application integration
* Cloud-based billing
* Obstacle detection
* Autonomous navigation
* Voice-assisted control

---

# Author

**Tanvi Nandkumar Shinde**
Co-Inventor – *Gesture-Controlled Smart Cart with Automated Billing and Real-Time Item Tracking*

---

# Disclaimer

This repository documents an academic project associated with the published Indian Patent **"Gesture-Controlled Smart Cart with Automated Billing and Real-Time Item Tracking" (Publication No. IN202411093531 A1)**.

The source code provided here is a reconstructed implementation based on the documented system architecture and is shared for educational, academic, and portfolio purposes. No patent license or other intellectual property rights are granted through this repository.

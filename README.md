# Wireless Anemometer System

![Status](https://img.shields.io/badge/Status-Archived-red)
![Platform](https://img.shields.io/badge/Platform-STM32%20%7C%20PC-blue)
![Language](https://img.shields.io/badge/Languages-C%2B%2B%20%7C%20Python-yellow)

> **⚠️ Project Status: Archived (June 2025)**
> This repository contains the source code submitted for my Bachelor's Thesis in Microengineering at **HEPIA** (Geneva). It is published for portfolio purposes and represents the state of development at the time of submission.

## 📋 Project Overview

This project consists of a complete wireless wind speed measurement system designed for wind tunnel applications. It retrofits a standard Schiltknecht anemometer with Zigbee connectivity, allowing for remote data acquisition, logging, and visualization.

### System Architecture
The system is composed of three main layers:
1.  **Sensor Node:** An XBee 3 module running MicroPython to read pulses from the anemometer.
2.  **Coordinator Unit:** An STM32 Nucleo-F411RE managing the network, a local OLED display, and SD card logging.
3.  **PC Interface:** A Python (Tkinter) application for real-time visualization and data export.

---

## 🛠️ Technical Stack

| Component | Technology | Description |
| :--- | :--- | :--- |
| **MCU** | STM32 Nucleo F411RE | Main Controller (Coordinator) |
| **Wireless** | Digi XBee 3 | Zigbee 3.0 Mesh Network |
| **Firmware** | C++ (PlatformIO) | Coordinator Logic |
| **Scripting** | MicroPython | Sensor Node Logic |
| **PC Software** | Python 3, Tkinter | Dashboard & Data Vis |
| **Protocols** | UART, SPI, I2C | Communication Interfaces |

---

## 📂 Repository Structure

```text
.
├── Firmware_STM32/      # Source code for the Nucleo F411RE (C++/PlatformIO)
│   ├── src/             # Main logic (State machine, Drivers)
│   ├── include/         # Header files
│   └── platformio.ini   # Project configuration
│
├── Firmware_XBee/       # Script for the Sensor Node
│   └── main.py          # MicroPython script for pulse counting
│
├── Software_PC/         # Desktop Dashboard Application
│   ├── ui/              # Tkinter GUI components
│   ├── serial_comm/     # Serial communication logic
│   ├── utils/           # Data plotting and management
│   └── main.py          # Entry point
│
├── docs/                # Documentation (Thesis PDF)
└── README.md
```

## 🚀 Getting Started

### 1. STM32 Firmware (Coordinator)
The firmware is built using **PlatformIO**.

1.  Open the `Firmware_STM32` folder in VS Code with the PlatformIO extension installed.
2.  Connect the Nucleo F411RE board via USB.
3.  Build and Upload using the PlatformIO toolbar.

**Pinout Configuration:**
* **PA9/PA10:** UART to XBee Coordinator.
* **I2C:** OLED Display (SSD1306).
* **SPI:** MicroSD Card Module.

### 2. XBee Configuration (Sensor Nodes)
The sensor nodes run a MicroPython script located in `Firmware_XBee/main.py`.

* **Hardware:** Digi XBee 3 Zigbee 3.0.
* **Tool:** Use **Digi XCTU** to configure the modules.

**Configuration Settings:**
* **Coordinator:** API Mode enabled (`AP=1`), Role: *Form Network*.
* **End Device:** Role: *Join Network*.
* **PAN ID:** Must match on all devices.
* **Input:** Pin `D3` (Anemometer Pulse).

### 3. PC Software (Dashboard)
The PC application visualizes data coming from the Nucleo via USB Serial.

**Prerequisites:**
* Python 3.x
* Required libraries:
  ```bash
  pip install pyserial matplotlib pillow
  ```

## 👤 Author
**David Lopes**

Master student in Electronic Engineering

Bachelor's Thesis, June 2025

HEPIA - Haute école du paysage, d'ingénierie et d'architecture de Genève
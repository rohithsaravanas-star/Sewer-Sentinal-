# 🕳️ Sewer Sentinel: Edge AI & LoRa Sewer Monitoring System

![PlatformIO](https://img.shields.io/badge/PlatformIO-Core-orange?logo=platformio)
![ESP32](https://img.shields.io/badge/Board-ESP32-red?logo=espressif)
![Edge AI](https://img.shields.io/badge/Edge%20AI-Edge%20Impulse-blue?logo=google)
![LoRa](https://img.shields.io/badge/Communication-LoRa%20433MHz-green)
![License](https://img.shields.io/badge/License-MIT-brightgreen)

**Sewer Sentinel** is an IoT and Edge AI-powered safety monitoring platform designed for underground sewers, manholes, and confined spaces. It continuously monitors hazardous gas concentration levels, temperature, and humidity, displays status on an OLED screen, triggers automated exhaust fan relay ventilation, and transmits telemetry wirelessly over **LoRa (433 MHz)** for remote worker safety tracking.

---

## 🌟 Key Features

- **🚨 Hazardous Gas Detection**: Real-time gas level monitoring using MQ-5 sensor with multi-stage alert thresholds (`SAFE`, `WARNING`, `DANGER`).
- **🌡️ Environmental Tracking**: Measures temperature and humidity via DHT22 / DHT11 sensor.
- **🌀 Automatic & Manual Ventilation Control**: Automatically activates the exhaust fan relay when hazardous gas levels surpass danger thresholds or via manual serial commands.
- **📺 On-Device OLED Interface**: Crisp real-time status output on a 0.96" SSD1306 OLED screen (128x64).
- **📻 Long-Range LoRa Telemetry**: Transmits sensor data wirelessly (433 MHz SPI LoRa transceiver) from underground sensors to a surface receiver unit.
- **🤖 Edge AI Integration Ready**: Structured to seamlessly integrate Edge Impulse micro-ML models for gas pattern classification and anomaly detection directly on the ESP32 microcontroller.
- **💻 Interactive Debug CLI**: Comprehensive serial console command set for testing states, manual fan toggling, and simulation.

---

## 🏗️ System Architecture

The project consists of two distinct hardware units:

```
                  +----------------------------------------------+
                  |              SENDER / SENSOR NODE            |
                  |                                              |
 [ MQ-5 Gas ] --->| ESP32 Dev Module                             |
 [ DHT Temp ] --->|  - Multi-threshold Gas Evaluation            |---> [ SSD1306 OLED ]
                  |  - Edge AI Anomaly Model Integration         |---> [ Relay Fan ]
                  |  - Serial Interactive CLI                    |
                  +----------------------+-----------------------+
                                         |
                                (LoRa 433 MHz Wireless)
                                         |
                                         v
                  +----------------------------------------------+
                  |            RECEIVER / GATEWAY NODE           |
                  |                                              |
                  | ESP32 Dev Module                             |
                  |  - SX1278 SPI LoRa Receiver                  |---> [ Serial / Dashboard ]
                  +----------------------------------------------+
```

---

## 📁 Repository Directory Structure

```
Sewer-Sentinel-PlatformIO-EdgeAI/
├── sender/                             # Transmitter / Sensor Node Project
│   ├── platformio.ini                  # PlatformIO dependencies & target settings
│   ├── src/
│   │   └── main.cpp                    # Sensor readings, OLED, relay logic & CLI
│   └── lib/
│       └── edge-impulse-placeholder/  # Placeholder & guide for Edge Impulse C++ SDK
├── receiver/                           # Gateway / Receiver Node Project
│   ├── platformio.ini                  # PlatformIO settings & Sandeep Mistry LoRa library
│   └── src/
│       └── main.cpp                    # LoRa packet reception & serial output
└── README.md                           # Project Documentation
```

---

## 🔌 Hardware Pinout & Components

### 1. Sender / Sensor Node (ESP32)

| Component | Pin / Interface | ESP32 GPIO Pin | Description |
| :--- | :--- | :--- | :--- |
| **MQ-5 Gas Sensor** | Analog Out (AO) | `GPIO 34` | Gas sensor analog input |
| **DHT22 Sensor** | Data Pin | `GPIO 27` | Temperature & humidity digital data |
| **Relay Module** | Control (IN) | `GPIO 26` | Fan power control relay |
| **SSD1306 OLED Display** | I2C SDA | `GPIO 21` | I2C Data line (Address `0x3C`) |
| **SSD1306 OLED Display** | I2C SCL | `GPIO 22` | I2C Clock line |
| **Power Supply** | VCC / GND | 5V / 3.3V / GND | Power input for sensors and peripherals |

### 2. Receiver / Gateway Node (ESP32 + SX1278 LoRa)

| Component | Pin / Interface | ESP32 GPIO Pin | Description |
| :--- | :--- | :--- | :--- |
| **SX1278 LoRa Module** | NSS / CS | `GPIO 5` | SPI Chip Select |
| **SX1278 LoRa Module** | RESET | `GPIO 14` | Reset Pin |
| **SX1278 LoRa Module** | DIO0 | `GPIO 2` | Interrupt Pin |
| **SX1278 LoRa Module** | SCK | `GPIO 18` | SPI Clock |
| **SX1278 LoRa Module** | MISO | `GPIO 19` | SPI Master In Slave Out |
| **SX1278 LoRa Module** | MOSI | `GPIO 23` | SPI Master Out Slave In |

---

## ⚡ Interactive Serial Commands (Sender Node)

Connect to the Sender ESP32 via Serial Terminal (Baud Rate: `115200`) to execute test keywords:

| Command | Action / Behavior |
| :--- | :--- |
| `safe` | Simulates safe conditions (`Gas: 500`, `Temp: 28.5°C`, `Humidity: 60%`). Fan stays `OFF`. |
| `warning` | Simulates warning conditions (`Gas: 1600`, `Temp: 30.0°C`, `Humidity: 65%`). |
| `danger` | Simulates critical gas levels (`Gas: 2300`, `Temp: 32.5°C`, `Humidity: 72%`). Relay activates fan `ON`. |
| `fanon` | Forces the exhaust fan Relay `ON` manually. |
| `fanoff` | Forces the exhaust fan Relay `OFF` manually. |
| `test` | Automated sequence running `SAFE` ➔ `WARNING` ➔ `DANGER` simulation cycles. |

---

## 🧠 Edge AI Model Integration

The project includes an Edge AI setup workflow for **Edge Impulse**:

1. **Collect Data**: Capture raw gas, temperature, and humidity sensor readings from sewer environments.
2. **Train Model**: Train a neural network or anomaly detection model on [Edge Impulse Studio](https://edgeimpulse.com/).
3. **Export C++ Library**: Download the deployment package as an **Arduino Library**.
4. **Deploy to Sender**:
   - Extract the library and place it inside `sender/lib/`.
   - In `sender/src/main.cpp`, include `#include <edge-impulse-sdk/classifier/ei_run_classifier.h>`.
   - Pass sensor buffer features to `ei_run_classifier()` to get real-time Edge AI classifications on chip.

---

## 🚀 Getting Started & Build Instructions

### Prerequisites
- [VS Code](https://code.visualstudio.com/) with [PlatformIO IDE Extension](https://platformio.org/platformio-ide) installed.
- ESP32 Development Boards (2 units for Sender & Receiver).

### Building & Flashing

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/your-username/Sewer-Sentinel-PlatformIO-EdgeAI.git
   cd Sewer-Sentinel-PlatformIO-EdgeAI
   ```

2. **Upload Sender Firmware**:
   - Open `sender` project in PlatformIO.
   - Connect the Sender ESP32 board to your computer.
   - Click **Build** and **Upload** (`env:esp32dev`).
   - Open Serial Monitor at **115200** baud rate.

3. **Upload Receiver Firmware**:
   - Open `receiver` project in PlatformIO.
   - Connect the Receiver ESP32 board.
   - Click **Build** and **Upload** (`env:esp32dev`).
   - Open Serial Monitor to verify received LoRa packets.

---

## 🛡️ Future Enhancements

- [ ] Direct LoRa packet transmission payload formatting between Sender and Receiver.
- [ ] Integration of GPS module for precise coordinate logging of manhole nodes.
- [ ] Battery fuel gauge and low-power sleep state implementation.
- [ ] Cloud Dashboard / Web interface integration for surface monitoring units.

---

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

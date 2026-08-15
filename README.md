# 🌱 Smart Plant Monitoring & Automatic Irrigation

<p align="center">

<img src="https://img.shields.io/badge/Embedded%20Systems-Project-00979D?style=for-the-badge&logo=arduino&logoColor=white"/>
<img src="https://img.shields.io/badge/Arduino-Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white"/>
<img src="https://img.shields.io/badge/Language-C%2FC%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white"/>
<img src="https://img.shields.io/badge/Status-Completed-success?style=for-the-badge"/>
<img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge"/>

</p>

<p align="center">

**🌱 Sense • 🧠 Decide • 💧 Automate**

*A sensor-driven embedded system for automatic plant irrigation and environmental monitoring.*

</p>

---

## 📌 Overview

The **Smart Plant Monitoring & Automatic Irrigation System** is an embedded system designed to monitor plant conditions and automatically control irrigation based on soil moisture.

The system combines **sensor acquisition, embedded decision logic, actuator control, and local data visualization** using an Arduino Uno.

### What it monitors

🌱 **Soil Moisture**
🌡️ **Temperature**
💧 **Humidity**

### What it controls

💧 **Water Pump**
🔊 **Buzzer**
💡 **Status LED**

### What it provides

🖥️ **16×2 I²C LCD**
📟 **Serial Monitoring**

---

## ✨ Features

<p align="center">

| Feature                     | Implementation |
| :-------------------------- | :------------: |
| 🌱 Soil Moisture Monitoring |        ✅       |
| 💧 Automatic Irrigation     |        ✅       |
| 🌡️ Temperature Monitoring  |        ✅       |
| 💦 Humidity Monitoring      |        ✅       |
| 🖥️ I²C LCD                 |        ✅       |
| 📟 Serial Logging           |        ✅       |
| ⚙️ Relay Pump Control       |        ✅       |
| 🔊 Buzzer Indication        |        ✅       |
| 💡 LED Status               |        ✅       |
| 🧩 Modular Firmware         |        ✅       |
| 🌐 IoT Connectivity         |       🔜       |

</p>

---

## 🛠️ Technology Stack

<p align="center">

<img src="https://img.shields.io/badge/Arduino%20Uno-00979D?style=flat-square&logo=arduino&logoColor=white"/>
<img src="https://img.shields.io/badge/C%2FC%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white"/>
<img src="https://img.shields.io/badge/I²C-Communication-orange?style=flat-square"/>
<img src="https://img.shields.io/badge/DHT11-Sensor-blue?style=flat-square"/>
<img src="https://img.shields.io/badge/Soil%20Moisture-Sensor-8BC34A?style=flat-square"/>
<img src="https://img.shields.io/badge/Relay-Control-red?style=flat-square"/>
<img src="https://img.shields.io/badge/Embedded-Firmware-6A1B9A?style=flat-square"/>

</p>

---

## 🏗️ System Architecture

```text
                         SMART PLANT SYSTEM

              ┌─────────────────────────────┐
              │        SENSOR LAYER         │
              │                             │
              │  🌱 Soil Moisture Sensor    │
              │  🌡️ DHT11                   │
              └──────────────┬──────────────┘
                             │
                             ▼
              ┌─────────────────────────────┐
              │         ARDUINO UNO         │
              │                             │
              │  • Sensor Acquisition       │
              │  • Data Processing          │
              │  • Decision Logic           │
              │  • System Control           │
              └──────────────┬──────────────┘
                             │
              ┌──────────────┼──────────────┐
              │              │              │
              ▼              ▼              ▼
        ┌──────────┐   ┌──────────┐   ┌────────────┐
        │   LCD    │   │  Serial  │   │ LED/Buzzer │
        │   I²C    │   │ Monitor  │   │   Status   │
        └──────────┘   └──────────┘   └────────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │ Relay Controller│
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │   Water Pump    │
                    └────────┬────────┘
                             │
                             ▼
                          🌱 Plant
```

---

## 🔄 How It Works

```text
Sensor Reading
      ↓
Read Soil Moisture
      ↓
Read Temperature & Humidity
      ↓
Arduino Processes Data
      ↓
Check Soil Condition
      ↓
 ┌────┴────┐
 │         │
DRY       WET
 │         │
 ▼         ▼
Pump ON   Pump OFF
 │         │
 └────┬────┘
      ↓
Update LCD / Serial / Status
      ↓
Repeat
```

---

## 📊 Example Output

```text
╔════════════════════════════════╗
║  SMART PLANT MONITORING        ║
╠════════════════════════════════╣
║ Temperature : 28.5 °C          ║
║ Humidity    : 65 %             ║
║ Soil        : 720              ║
║ Status      : DRY              ║
║ Pump        : ACTIVE            ║
╚════════════════════════════════╝

[PUMP] ON
```

---

## 🔧 Hardware

| Component            | Qty | Purpose                |
| :------------------- | :-: | :--------------------- |
| Arduino Uno          |  1  | Main controller        |
| DHT11                |  1  | Temperature & humidity |
| Soil Moisture Sensor |  1  | Soil monitoring        |
| 5V Relay Module      |  1  | Pump switching         |
| Water Pump           |  1  | Irrigation             |
| 16×2 I²C LCD         |  1  | Data display           |
| Buzzer               |  1  | Audio indication       |
| LED                  |  1  | Status indication      |

📄 **Detailed hardware:** [`hardware/components_list.md`](hardware/components_list.md)

---

## 🔌 Pin Configuration

| Module        |  Arduino Uno  | Function               |
| :------------ | :-----------: | :--------------------- |
| Soil Moisture | As configured | Moisture measurement   |
| DHT11         | As configured | Temperature / Humidity |
| LCD SDA       |       A4      | I²C Data               |
| LCD SCL       |       A5      | I²C Clock              |
| Relay         | As configured | Pump control           |
| Buzzer        | As configured | Alert                  |
| LED           | As configured | Status                 |

📄 **Full pin configuration:** [`hardware/pin_configuration.md`](hardware/pin_configuration.md)

---

## 📂 Project Structure

```text
smart-plant-monitoring-system/
│
├── firmware/
│   ├── main.cpp
│   ├── config.h
│   └── drivers/
│       ├── dht_sensor.c
│       ├── soil_sensor.c
│       └── lcd_i2c.c
│
├── hardware/
│   ├── components_list.md
│   └── pin_configuration.md
│
├── docs/
│
├── test/
│   └── test_cases.md
│
├── README.md
└── LICENSE
```

---

## 🧪 Testing

The system is validated across the main operating conditions.

| Test Condition    | Expected Result                  |
| :---------------- | :------------------------------- |
| Dry soil          | Pump ON                          |
| Wet soil          | Pump OFF                         |
| DHT11 reading     | Temperature & humidity available |
| LCD communication | Values displayed                 |
| Relay activation  | Pump control triggered           |
| Serial monitoring | Sensor data logged               |
| Buzzer / LED      | Correct status indication        |

📄 **Test cases:** [`test/test_cases.md`](test/test_cases.md)

---

## 🚀 Getting Started

### Clone

```bash
git clone https://github.com/sunilmohanty23/smart-plant-monitoring-system.git
cd smart-plant-monitoring-system
```

### Upload Firmware

1. Open the firmware in Arduino IDE.
2. Select **Arduino Uno**.
3. Select the correct COM port.
4. Connect the hardware according to the pin configuration.
5. Upload the firmware.
6. Open Serial Monitor.

---

## 🔮 Roadmap

* [x] Soil moisture monitoring
* [x] Automatic irrigation
* [x] Temperature monitoring
* [x] Humidity monitoring
* [x] LCD interface
* [x] Serial monitoring
* [x] Relay-based pump control
* [x] Modular firmware structure
* [ ] ESP32 integration
* [ ] MQTT connectivity
* [ ] Cloud monitoring
* [ ] Web dashboard
* [ ] Mobile notifications
* [ ] Remote pump control
* [ ] Adaptive irrigation
* [ ] Custom PCB
* [ ] Solar-powered operation

---

## 👨‍💻 Author

**Sunil Kumar Mohanty**

Electronics & Telecommunication Engineering
**Focus:** Embedded Systems & IoT

<p>
<a href="https://github.com/sunilmohanty23">
<img src="https://img.shields.io/badge/GitHub-sunilmohanty23-181717?style=for-the-badge&logo=github&logoColor=white"/>
</a>
<a href="https://www.linkedin.com/in/sunil-mohanty5/">
<img src="https://img.shields.io/badge/LinkedIn-Sunil%20Mohanty-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white"/>
</a>
</p>

---

## 📄 License

This project is licensed under the **MIT License**.

See [`LICENSE`](LICENSE) for details.

---

<p align="center">

### 🌱 Sense → Decide → Act

**Building practical embedded systems for smarter automation.**

</p>

# 🌱 Smart Plant Monitoring System

An embedded system project for **automatic plant watering** using soil moisture sensing, environmental monitoring, and relay-based pump control.

---

## 📌 Overview

This system continuously monitors:

* 🌡️ Temperature
* 💧 Humidity
* 🌱 Soil Moisture

Based on soil conditions, it **automatically controls a water pump** to maintain optimal plant health.

---

## 🚀 Features

* ✅ Automatic irrigation system
* ✅ Soil moisture-based decision making
* ✅ Temperature & humidity monitoring (DHT11)
* ✅ LCD display (16x2 I2C)
* ✅ Serial data logging
* ✅ Buzzer & LED status indication
* ✅ Modular driver-based code structure

---

## 🧠 Working Principle

```text
Soil Sensor → Arduino → Decision Logic → Relay → Water Pump
                         ↓
              LCD / Serial / Buzzer / LED
```

* If soil is **dry** → Pump turns ON
* If soil is **wet** → Pump turns OFF
* Sensor data is continuously displayed and logged

---

## 🛠️ Hardware Used

* Arduino Uno
* DHT11 Temperature & Humidity Sensor
* Soil Moisture Sensor
* Relay Module (5V)
* Water Pump
* LCD 16x2 (I2C)
* Buzzer
* LED
* Power Supply

👉 See full details: `hardware/components_list.md`

---

## 🔌 Pin Configuration

👉 Refer: `hardware/pin_configuration.md`

---

## 📁 Project Structure

```text
smart-plant-monitoring-system/
│
├── firmware/
│   ├── main.cpp
│   ├── config.h
│   └── drivers/
│       ├── dht_sensor.c
│       ├── soil_sensor.c
│       ├── lcd_i2c.c
│
├── hardware/
│   ├── components_list.md
│   └── pin_configuration.md
│
├── docs/
├── test/
│   └── test_cases.md
│
├── README.md
├── LICENSE
```

---

## 🧪 Testing

Test cases included for:

* Sensor validation
* Pump activation logic
* Error handling
* Display updates

👉 See: `test/test_cases.md`

---

## 📊 Sample Output (Serial Monitor)

```text
[PUMP] ON
Temp: 28.5 C
Humidity: 65 %
Soil: 720
Pump: ACTIVE
```

---

## ⚙️ How to Run

1. Clone the repository:

```bash
git clone https://github.com/sunilmohanty23/smart-plant-monitoring-system.git
```

2. Open in Arduino IDE / VS Code

3. Upload code to Arduino

4. Connect hardware as per pin configuration

---

## 🔮 Future Improvements

* 🌐 IoT integration (MQTT / Node-RED)
* 📱 Mobile app monitoring
* ⚡ Low power optimization
* 🧠 TinyML-based plant health prediction

---

## 👨‍💻 Author

**Sunil Kumar Mohanty**

🔗 LinkedIn: https://www.linkedin.com/in/sunil-mohanty5


---

## 📜 License

This project is licensed under the MIT License.

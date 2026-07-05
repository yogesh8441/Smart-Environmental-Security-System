# Smart-Environmental-Security-System
IoT Based Smart Environmental Security System using ESP32, PIR Sensor, DHT22, Thing Speak, OLED Display and Telegram Bot.
# 🔒 Smart Environmental Security System using ESP32

An IoT-based Smart Environmental Security System developed using **ESP32**, **PIR Motion Sensor**, **DHT22**, **OLED Display**, **ThingSpeak Cloud**, and **Telegram Bot** for real-time monitoring and instant security alerts.

---

## 📌 Project Overview

This project continuously monitors the surrounding environment for human motion, temperature, and humidity. Whenever motion is detected, the system immediately activates local alerts (LED & Buzzer), displays the alert on the OLED display, uploads sensor data to the ThingSpeak cloud platform, and sends an instant Telegram notification with real-time date and time.

---

## ✨ Features

- 🚨 Real-Time Motion Detection
- 🌡 Temperature Monitoring
- 💧 Humidity Monitoring
- 📺 OLED Display Interface
- 🔴 LED & 🔊 Buzzer Alert
- ☁️ ThingSpeak Cloud Monitoring
- 📱 Telegram Instant Notification
- 🕒 NTP Real-Time Clock
- 📊 Motion Counter
- 📡 Wi-Fi Connectivity

---

## 🛠 Hardware Components

- ESP32 DevKit V1
- PIR Motion Sensor
- DHT22 Sensor
- OLED Display (128×64 I2C)
- LED
- Buzzer
- Breadboard
- Jumper Wires

---

## 💻 Software Used

- Arduino IDE
- Wokwi Simulator
- ThingSpeak Cloud Platform
- Telegram Bot API
- GitHub

---

## ⚙️ Working Principle

1. ESP32 connects to Wi-Fi.
2. Reads data from the PIR Motion Sensor.
3. Reads Temperature & Humidity using DHT22.
4. Displays sensor readings on the OLED Display.
5. Uploads sensor data to ThingSpeak Cloud.
6. Sends Telegram notification whenever motion is detected.
7. Continuously repeats the monitoring process.

---

## 📷 Project Images

### 🔹 Circuit Diagram
(Add Circuit Screenshot Here)

### 🔹 OLED Display
(Add OLED Screenshot Here)

### 🔹 ThingSpeak Dashboard
(Add Dashboard Screenshot Here)

### 🔹 Telegram Notification
(Add Telegram Screenshot Here)

---

## 📊 Cloud Dashboard

ThingSpeak Dashboard displays:

- Motion Status
- Temperature
- Humidity
- Motion Counter

---

## 📱 Telegram Notification

The system sends the following information:

- Motion Status
- Temperature
- Humidity
- Motion Count
- Date & Time

---

## 🚀 Applications

- Home Security
- Office Monitoring
- Smart Buildings
- Industrial Safety
- Warehouse Monitoring
- Laboratory Monitoring

---

## 🔮 Future Scope

- ESP32-CAM Integration
- Face Recognition
- Mobile Application
- PCB Design
- GPS Tracking
- SD Card Data Logging
- AI-Based Intrusion Detection

---

## 📂 Repository Structure

```
Smart-Environmental-Security-System
│
├── Code
│   └── Smart_Environmental_Security_System.ino
│
├── Images
│   ├── Circuit.png
│   ├── OLED.png
│   ├── Dashboard.png
│   └── Telegram.png
│
├── Report
│   └── Internship_Report.pdf
│
└── README.md
```

---

## 👨‍💻 Author

**Yogesh Kumar**

👉 **Wokwi Project** : https://wokwi.com/projects/468277906047676417

---

## ⭐ If you like this project

Please give this repository a ⭐ on GitHub.

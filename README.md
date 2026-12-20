# 🚨 GoldenHour Guardian
### IoT-Based Smart Accident Detection and Automated Emergency Alert System for Two-Wheeler Riders

## 📌 Project Overview

GoldenHour Guardian is an IoT-based accident detection and emergency alert system designed to improve the safety of two-wheeler riders.

The system uses an ESP32 microcontroller and an MPU6050 accelerometer and gyroscope sensor to identify potential accident conditions.

When a potential accident is detected, the system activates a 10-second countdown, allowing the rider to cancel the emergency alert using a pushbutton if they are safe.

If the rider does not respond within the countdown, the ESP32 automatically generates an emergency alert and transmits the accident information through Wi-Fi using the MQTT protocol to a HiveMQ broker.

The connected emergency dashboard displays the accident status, severity, impact value, and location information.

## 🎯 Problem Statement

Road accidents involving two-wheeler riders can result in serious injuries. In some situations, riders may become unconscious or unable to contact emergency services.

Delayed accident identification and emergency notification can affect the time taken to provide assistance.

Our project aims to reduce this delay through automated accident detection and emergency notification.

## 💡 Proposed Solution

We propose an IoT-based system that:

- Monitors rider movement using an MPU6050 sensor.
- Identifies potential accident conditions.
- Activates a 10-second emergency countdown.
- Allows the rider to cancel false alerts using a pushbutton.
- Generates an emergency message if the rider does not respond.
- Transmits accident information through Wi-Fi and MQTT.
- Displays emergency information on a web dashboard.

## ⚙️ Working Methodology

1. **Motion Monitoring:** The MPU6050 sensor monitors acceleration and angular movement.

2. **Accident Detection:** The ESP32 processes the sensor information and identifies potential accident conditions. The current demonstration also supports manual crash simulation.

3. **Emergency Countdown:** When a crash condition is triggered, a 10-second countdown begins.

4. **Emergency Cancellation:** The rider can press the pushbutton to cancel the alert.

5. **Alert Generation:** If there is no response, the system generates an emergency JSON message.

6. **MQTT Communication:** ESP32 sends the emergency information through Wi-Fi using MQTT to the HiveMQ broker.

7. **Dashboard Monitoring:** The emergency dashboard receives and displays the accident information automatically.

## 🔧 Hardware Components

- ESP32 Microcontroller
- MPU6050 Accelerometer and Gyroscope
- OLED Display (SSD1306)
- Pushbutton
- Buzzer
- LED

## 💻 Software and Technologies

| Technology | Purpose |
|---|---|
| Wokwi | Circuit design and simulation |
| Arduino Framework (C++) | ESP32 programming |
| HiveMQ | MQTT broker |
| MQTT | Message communication |
| Wi-Fi | Wireless connectivity |
| HTML | Dashboard structure |
| CSS | Dashboard styling |
| JavaScript | Dashboard functionality |
| JSON | Emergency data format |
| Netlify | Dashboard hosting, if deployed |

## 📡 MQTT Communication

**MQTT Topic:**

`goldenhour/accident`

**Example Emergency Message:**

```json
{
  "event": "CRASH_DETECTED",
  "severity": "MEDIUM",
  "impact": 35.00,
  "latitude": 13.082700,
  "longitude": 80.270700,
  "status": "EMERGENCY_ALERT"
}
```

The coordinates in the current prototype are simulated Chennai location coordinates.

## 🌐 Emergency Dashboard

The dashboard displays:

- Accident detection status
- Emergency alert status
- Accident severity
- Impact value
- Simulated GPS coordinates
- Emergency location map

## ✨ Key Features

- IoT-based accident monitoring
- MPU6050 sensor integration
- 10-second emergency countdown
- Pushbutton-based emergency cancellation
- Buzzer and LED emergency indication
- Accident severity classification
- Wi-Fi connectivity
- MQTT-based emergency communication
- Real-time dashboard updates

## 🧪 Implementation and Testing

The prototype has been developed and tested using Wokwi simulation.

The following functionalities have been demonstrated:

- ESP32 and sensor integration
- Manual crash simulation
- Emergency countdown
- Pushbutton cancellation
- Buzzer and LED indication
- MQTT message transmission
- HiveMQ broker communication
- Automatic dashboard updates

## 🚀 Future Enhancements

- Integration of a physical GPS module for live location tracking.
- Real-time emergency contact notifications.
- Nearest hospital identification.
- Integration with ambulance and emergency response services.
- Physical helmet-mounted prototype.
- Machine learning-based accident detection.
- Cloud-based accident history and monitoring.

## 🎯 Expected Impact

GoldenHour Guardian aims to reduce delays in emergency notification and improve two-wheeler rider safety by providing an automated accident alert mechanism.

## ⚠️ Project Limitations

- The current prototype is demonstrated using Wokwi simulation.
- GPS coordinates are simulated rather than obtained from a physical GPS module.
- Emergency alerts are demonstrated through an MQTT-connected dashboard.
- Real-world motorcycle accident validation and ambulance dispatch are not implemented.

## 👩‍💻 Project Information

**Project Name:** GoldenHour Guardian

**Domain:** Internet of Things (IoT)

**Application:** Road Safety and Emergency Response

**Controller:** ESP32

**Communication Protocol:** MQTT

**MQTT Broker:** HiveMQ

---

**GoldenHour Guardian – Every Second Matters. Every Life Counts.** 

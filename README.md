# 🔥 Smart IoT Fire Detection System

## 📌 About the Project

The Smart IoT Fire Detection System is an IoT-based project designed to monitor smoke, flame, and temperature in two different rooms.

The system uses Arduino Uno as the central controller to collect and process sensor data from both rooms. An ESP32 receives the processed data through serial communication and uses Wi-Fi connectivity to send real-time WhatsApp alert notifications to the administrator through Circuit Digest Cloud.

An LCD displays sensor readings and alert information, while a buzzer provides an immediate warning when smoke or fire is detected.

## ✨ Features

- Two-room fire and smoke monitoring.
- Real-time smoke detection.
- IR flame detection.
- Temperature monitoring.
- Centralized monitoring using Arduino Uno.
- ESP32-based Wi-Fi connectivity.
- WhatsApp alert notifications to the administrator.
- LCD display for sensor readings and alerts.
- Buzzer-based warning system.
- Room-wise hazard identification.

## 🛠️ Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| ESP32 | 1 |
| MQ-2 Smoke Sensor | 2 |
| IR Flame Sensor | 2 |
| DHT11 Temperature Sensor | 2 |
| 16x2 I2C LCD Display | 1 |
| Buzzer | 1 |
| Connecting Wires | As required |

## 💻 Technologies Used

- Arduino IDE
- Embedded C / Arduino Programming
- Arduino Uno
- ESP32 Wi-Fi
- Serial Communication (TX/RX)
- Circuit Digest Cloud
- WhatsApp Notifications

## ⚙️ Working Principle

1. Each room contains an MQ-2 smoke sensor, IR flame sensor, and DHT11 temperature sensor.
2. The sensors continuously monitor the environmental conditions of both rooms.
3. Arduino Uno collects and processes the sensor readings.
4. The system identifies the room where abnormal conditions are detected.
5. The LCD displays sensor readings and alert information.
6. The buzzer activates when the programmed smoke or fire alert condition is detected.
7. Arduino Uno sends the processed data to ESP32 through serial communication (TX/RX).
8. ESP32 connects to Wi-Fi and communicates with Circuit Digest Cloud.
9. A WhatsApp alert notification is sent to the administrator's registered mobile number.

## 🏢 Applications

- College campuses
- Educational laboratories
- Office buildings
- Industrial environments
- Multi-room buildings

## 🚀 Future Enhancements

- Web-based monitoring dashboard.
- Mobile application integration.
- Cloud-based sensor data storage.
- Expansion to multiple rooms.
- Improved alert management.

## 👩‍💻 Developer

**Foram**  
Computer Engineering Student

## 📄 License

This project is developed for educational purposes.

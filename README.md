# 🚴‍♂️ Smart Bike Dashboard  
*A high-school era embedded systems project integrating Arduino microcontrollers, sensors, and a custom 3D-printed bike-mounted enclosure.*

This project turns a regular bicycle into a **simple smart bike** by collecting and displaying live environmental and timing data. It uses an **Arduino Nano** for sensing and an **ESP8266** for visualization on a TFT display, all mounted inside a custom 3D-printed case.

Although originally built during high school, it remains an important milestone in my embedded development journey and demonstrates early experience in firmware development, serial communication, sensor integration, and hardware design.

---

## ✨ Features
- **Live Temperature & Humidity** using DHT11  
- **Real-time Clock** using DS1302 RTC  
- **Custom Serial Protocol** between Arduino Nano ↔ ESP8266  
- **TFT Display Interface** (ILI9341)  
- **3D-Printed Bike-Mountable Case**  
- Modular architecture for adding features (speed, GPS, etc.)

---

## 🧱 System Architecture

### **Arduino Nano (Sensor Unit)**
- Reads:
  - Temperature & humidity (DHT11)  
  - Time (DS1302 RTC)
- Packages values into a small serial frame
- Sends data to the ESP8266 over **SoftwareSerial**

### **ESP8266 (Display Unit)**
- Receives framed sensor data  
- Drives the TFT display to show:
  - Temperature  
  - Humidity  
  - Current time  

### **3D-Printed Enclosure**
- Custom `.stl` case designed to mount on the bike  
- Holds the display, Nano, ESP8266, and wiring neatly

---

## 📁 Repository Structure
```
SmartBike/
├── firmware/
│   ├── NanoSketch.ino
│   ├── MainESP8266.ino
│   └── libraries/
├── hardware/
│   └── 3D_Files/
│       └── *.stl
└── README.md
```
---

## 🛠️ Hardware List
- **Arduino Nano**  
- **ESP8266** (NodeMCU or similar)  
- **DHT11 temperature & humidity sensor**  
- **DS1302 RTC module**  
- **2.4"/2.8" TFT Display (ILI9341)**  
- 3D-printed bike case (.stl files included)  
- Jumper wires / perfboard  

---

## 🔌 Data Flow
1. Arduino Nano reads sensors  
2. Adds timestamp from RTC  
3. Sends a framed message via serial  
4. ESP8266 parses and updates the display  

---

## 🧪 Possible Future Upgrades
- Add **GPS** for ride tracking  
- Add BLE/WiFi ride logging  
- Redesign the UI  
- Create a custom PCB  

---

## 📜 Notes
This project was built during high school. It is uploaded now to showcase early embedded systems experience and the progression of my hardware & firmware skills.


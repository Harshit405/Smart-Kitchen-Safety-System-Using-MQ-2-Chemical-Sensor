# Smart Kitchen Safety System Using MQ-2 Chemical Sensor

### Design and Development of a Real-Time Gas and Smoke Detection System

---

## 📖 Overview

The **Smart Kitchen Safety System** is an embedded IoT-based solution designed to detect hazardous gas leaks and smoke in real time within a kitchen environment. Using the **MQ-2 chemical sensor**, the system continuously monitors the concentration of LPG, propane, methane, smoke, and other combustible gases, triggering immediate audio-visual alerts and, optionally, remote notifications when unsafe levels are detected.

This project aims to reduce the risk of kitchen fires, gas leak explosions, and carbon-related accidents by providing early warning and automated safety response.

---

## 🎯 Objectives

- Continuously monitor kitchen air quality for combustible gases and smoke.
- Provide real-time local alerts (buzzer, LED, LCD display) upon gas/smoke detection.
- Enable remote monitoring and notification via Wi-Fi/IoT (optional module).
- Automate safety responses such as triggering an exhaust fan or gas valve solenoid shutoff.
- Deliver a low-cost, reliable, and scalable safety solution for residential and commercial kitchens.

---

## ⚙️ System Architecture

```
 ┌────────────┐      ┌───────────────┐      ┌───────────────┐
 │  MQ-2 Gas   │ ---> │  Microcontroller│ ---> │  Alert System │
 │   Sensor    │      │ (Arduino/ESP32) │      │ (Buzzer/LED)  │
 └────────────┘      └───────────────┘      └───────────────┘
```

---

## 🧰 Hardware Components

| Component | Description | Quantity |
|---|---|---|
| MQ-2 Gas/Smoke Sensor | Detects LPG, propane, methane, smoke, CO | 1 |
| Microcontroller (Arduino Uno / ESP32) | Core processing unit | 1 |
| Buzzer | Audible alarm | 1 |
| LEDs (Red/Green) | Visual status indicators | 2–3 |
| 16x2 LCD / OLED Display | Real-time gas concentration display | 1 |
| Relay Module | Controls exhaust fan / solenoid valve | 1 |
| Exhaust Fan (optional) | Ventilation on gas detection | 1 |
| Wi-Fi Module (ESP8266/ESP32 built-in) | Remote alerts via IoT | 1 |
| Power Supply (5V/9V) | System power | 1 |
| Jumper Wires & Breadboard/PCB | Circuit connections | — |

---

## 🔌 Circuit Connections (Example: Arduino Uno)

| MQ-2 Sensor Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| A0 (Analog Out) | A0 |
| D0 (Digital Out) | D2 (optional) |

| Peripheral | Arduino Pin |
|---|---|
| Buzzer | D8 |
| Red LED | D7 |
| Green LED | D6 |
| Relay IN | D5 |
| LCD (I2C) | SDA/SCL (A4/A5) |

---

## 💻 Software Requirements

- Arduino IDE (v1.8+ or 2.x)
- Required Libraries:
  - `LiquidCrystal_I2C.h`
  - `Wire.h`
  - `ESP8266WiFi.h` / `WiFi.h` (if using IoT module)
- Blynk / Firebase / ThingSpeak (optional, for cloud dashboard and mobile alerts)

---

## 🧪 Working Principle

1. The MQ-2 sensor's sensing element reacts to combustible gases and smoke particles, changing its resistance proportionally to gas concentration.
2. The microcontroller reads this analog voltage and converts it into a PPM (parts-per-million) gas concentration value.
3. If the concentration exceeds a predefined safety threshold:
   - The buzzer and red LED activate immediately.
   - The LCD displays a warning message with the gas level.
   - The relay can trigger an exhaust fan or cut off the gas supply valve.
   - A notification is sent to the user's smartphone via the IoT module (if configured).
4. When gas levels return to normal, the system resets automatically to standby mode (green LED).

---

## 📝 Sample Arduino Code

```cpp
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define MQ2_PIN A0
#define BUZZER_PIN 8
#define RED_LED 7
#define GREEN_LED 6
#define RELAY_PIN 5
#define GAS_THRESHOLD 300  // Adjust based on calibration

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.print("System Ready...");
  delay(2000);
}

void loop() {
  int gasValue = analogRead(MQ2_PIN);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Gas Level: ");
  lcd.print(gasValue);

  if (gasValue > GAS_THRESHOLD) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RELAY_PIN, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("!! GAS ALERT !!");
    Serial.println("WARNING: Gas leak detected!");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RELAY_PIN, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: Safe");
  }

  delay(1000);
}
```

---

## 🛠️ Installation & Setup

1. **Assemble the hardware** as per the circuit connections above.
2. **Install Arduino IDE** and required libraries via Library Manager.
3. **Connect the microcontroller** to your PC via USB.
4. **Upload the code** (`smart_kitchen_safety.ino`) to the board.
5. **Calibrate the MQ-2 sensor** by letting it warm up for 20–24 hours on first use (standard for MQ-series sensors) and adjust the `GAS_THRESHOLD` value based on your environment's baseline readings.
6. **Power the system** and monitor the LCD/Serial Monitor for real-time readings.
7. *(Optional)* Configure Wi-Fi credentials and cloud/app API keys for remote alerts.

---

## 📊 Testing & Calibration

- Test the system using a small, controlled source of gas (e.g., a lighter held at a safe distance without ignition) to verify sensor response.
- Record baseline (clean air) sensor values and adjust `GAS_THRESHOLD` accordingly.
- Verify buzzer, LED, and relay activation at threshold crossing.
- Test IoT alert delivery (if implemented) for latency and reliability.

---

## 🚀 Future Enhancements

- Integration of multiple sensor types (MQ-7 for CO, flame sensors) for multi-hazard detection.
- Mobile app with push notifications and historical data logging.
- Machine learning-based anomaly detection to reduce false positives.
- Battery backup and solar power integration for uninterrupted operation.
- Integration with home automation systems (Google Home, Alexa).

---

## ⚠️ Safety Notes

- This system is a **supplementary safety aid** and should not replace certified gas detectors, smoke alarms, or professional safety inspections.
- Always test with caution and follow proper safety protocols when working with real gas sources.
- Recalibrate the sensor periodically for accurate readings, as MQ-2 sensor sensitivity can drift over time.

---

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).

---

## 👤 Author

Developed as part of an academic/engineering project on IoT-based home safety systems.

---

## 🙏 Acknowledgments

- MQ-2 sensor datasheet and manufacturer documentation
- Arduino and ESP32 open-source community
- Related research on IoT-based gas leakage detection systems

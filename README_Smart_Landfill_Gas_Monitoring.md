# Smart Landfill Gas Monitoring System

An ESP32-based IoT prototype designed to monitor environmental conditions and gas-sensor responses, display readings locally, and provide alerts through an LCD and a Wi-Fi dashboard.

## 1. Project Overview

The **Smart Landfill Gas Monitoring System** is an IoT-based environmental monitoring prototype intended to support the observation of gas-related conditions in landfill environments.

The system uses an ESP32 microcontroller connected to an MQ-2 gas sensor and a DHT22 temperature and humidity sensor. It processes sensor readings, displays information on a 16×2 LCD, and makes live readings available through a web dashboard accessible over the local Wi-Fi network.

The hardware components, including the ESP32 and sensors, have been soldered onto a PCB to create a more permanent prototype assembly.

The system also includes visual and audible alerts using red and green LEDs and a buzzer.

## 2. Project Objectives

- Monitor gas-sensor responses using an MQ-2 sensor.
- Measure ambient temperature and humidity using a DHT22.
- Display sensor readings on a 16×2 I2C LCD.
- Provide a live monitoring dashboard over local Wi-Fi.
- Indicate prototype alert conditions using LEDs and a buzzer.
- Maintain a temporary history of sensor readings.
- Allow recorded readings to be downloaded as a CSV file.
- Develop a compact, soldered PCB-based hardware prototype.

## 3. Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32-WROOM-32 development board | 1 | Main controller and Wi-Fi communication |
| MQ-2 gas sensor | 1 | Combustible-gas and smoke response |
| DHT22 sensor | 1 | Temperature and humidity measurement |
| 16×2 I2C LCD | 1 | Local display |
| Red LED | 1 | Prototype warning indication |
| Green LED | 1 | Normal-status indication |
| Buzzer | 1 | Audible prototype alert |
| PCB board | 1 | Permanent circuit assembly |
| Connecting wires and solder | As required | Electrical connections |
| USB power/programming cable | 1 | Programming and power |

## 4. Hardware Assembly and PCB Integration

The project has progressed from individual component connections to a soldered PCB-based prototype.

The ESP32 development board and sensors have been soldered onto the PCB to provide a more permanent hardware arrangement.

### Current assembly status

- ESP32 development board: soldered onto the PCB.
- MQ-2 gas sensor: integrated into the PCB assembly.
- DHT22 sensor: integrated into the PCB assembly.
- Other peripherals: connected according to the circuit arrangement and project wiring.

The PCB assembly is intended to reduce loose connections and make the prototype easier to handle during testing and demonstrations.

**Note:** The completed soldered assembly still requires electrical inspection and functional testing to confirm that all connections operate correctly.

## 5. ESP32 Pin Configuration

The current Arduino firmware uses the following pin assignments:

| Component | ESP32 GPIO |
|---|---|
| MQ-2 analog output | GPIO 34 |
| DHT22 data | GPIO 4 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |
| Red LED | GPIO 27 |
| Green LED | GPIO 26 |
| Buzzer | GPIO 25 |

The pin assignments should remain consistent between the physical PCB connections and the Arduino firmware.

**Electrical considerations:**
- ESP32 GPIO pins operate at 3.3V logic levels.
- The MQ-2 analog output must be appropriately conditioned so that it does not exceed the ESP32 ADC input voltage.
- The LCD I2C interface must not expose ESP32 GPIO pins to 5V.
- The MQ-2 heating element requires an appropriate power supply.
- All connected modules must have compatible power and ground arrangements.

## 6. Software and Development Environment

### Development environment

- Arduino IDE 2.3.6
- ESP32 board support package
- C++ (Arduino framework)

### Libraries

The firmware uses:

- `WiFi.h` – Wi-Fi connectivity.
- `WebServer.h` – Local HTTP web server.
- `Wire.h` – I2C communication.
- `LiquidCrystal_I2C.h` – LCD control.
- `DHT.h` – DHT22 sensor readings.
- `math.h` – Mathematical operations.

## 7. System Architecture

The system follows a simple sensor-to-controller-to-display architecture.

```text
          MQ-2 Gas Sensor
                 |
                 |
             ESP32
                 |
        +--------+---------+
        |        |         |
      DHT22    16x2 LCD   LEDs/Buzzer
        |        |         |
        +--------+---------+
                 |
              Wi-Fi
                 |
          Local Web Server
                 |
          Web Dashboard
                 |
       Live Data and History
```

The ESP32 collects sensor readings, processes the information, updates the LCD and alert indicators, and serves the readings through its local web server.

## 8. Monitoring and Alert System

### Gas monitoring

The MQ-2 sensor provides an analog reading through GPIO 34.

The current firmware uses a configurable raw ADC threshold:

- Default demonstration threshold: `1800`

This value is a prototype setting and is not a calibrated gas concentration or an established safety limit.

### Temperature monitoring

The DHT22 measures ambient temperature and humidity.

The current demonstration temperature threshold is:

- Default demonstration threshold: `50°C`

This is a configurable prototype alert setting, not a certified environmental or safety threshold.

### Alert indications

| Condition | Green LED | Red LED | Buzzer |
|---|---|---|---|
| Normal prototype status | ON | OFF | OFF |
| Prototype threshold exceeded | OFF | ON | ON |

The alert indicators communicate the prototype's programmed status. They must not be used as the basis for real-world evacuation or gas-safety decisions.

## 9. LCD Display

The system uses a 16×2 I2C LCD to display sensor information locally.

The LCD alternates between two information screens approximately every three seconds.

**Screen 1: Temperature and Humidity**

Displays the DHT22 temperature and humidity readings.

**Screen 2: Gas Monitoring**

Displays the MQ-2 raw analog reading and the prototype alert status.

The LCD allows users to observe the system without accessing the web dashboard.

## 10. Web Dashboard

The ESP32 hosts a web dashboard on port 80.

Users connected to the same Wi-Fi network can access it through the ESP32's assigned local IP address.

### Dashboard features

- Live temperature readings.
- Live humidity readings.
- MQ-2 raw ADC readings.
- Prototype alert status.
- DHT22 sensor status.
- LED and buzzer status.
- System uptime.
- Total sample count.
- Live MQ-2 chart.
- Sensor history table.
- CSV data export.

### Dashboard update interval

The dashboard requests updated readings approximately every two seconds.

The dashboard is designed for local network access and does not currently require a cloud server.

## 11. Data Logging and History

The firmware maintains a circular history buffer containing up to 60 sensor records in ESP32 RAM.

The dashboard retrieves the available history and displays it in a table.

Users can export the available records as a CSV file for further analysis.

**Current limitations:**

- The history is stored in RAM.
- Records are lost when the ESP32 restarts or loses power.
- The system does not currently provide permanent database storage.
- The recorded elapsed time represents time since startup, not a calendar date and time.

## 12. PCB Prototype Development Status

The project has progressed through the following stages:

| Development stage | Status |
|---|---|
| Project planning | Completed |
| Component selection | Completed |
| ESP32 firmware development | Implemented |
| MQ-2 integration | Assembled |
| DHT22 integration | Assembled |
| LCD integration | Implemented |
| Wi-Fi connectivity | Implemented |
| Local web dashboard | Implemented |
| LED and buzzer alerts | Implemented |
| PCB soldering and assembly | Completed |
| Full PCB electrical inspection | Pending |
| Complete system testing on PCB | Pending |
| Sensor calibration | Pending |
| Long-term data storage | Planned |

## 13. Future Improvements

Possible future improvements include:

- Integrating a dedicated methane sensor.
- Integrating a dedicated NDIR CO₂ sensor.
- Adding permanent data storage using an SD card or database.
- Adding accurate date and time using NTP or an RTC module.
- Improving sensor calibration and data analysis.
- Introducing secure remote monitoring.
- Adding more advanced environmental trend visualizations.
- Developing a protective enclosure for the PCB assembly.
- Conducting controlled, manufacturer-approved sensor validation.

## 14. Safety and Technical Limitations

This project is an educational IoT prototype.

The MQ-2 readings are raw sensor responses and must not be interpreted as accurate methane or CO₂ concentrations without appropriate sensor selection, calibration, and validation.

The prototype is not certified for landfill gas detection, hazardous-area operation, or emergency warning applications.

Do not expose the prototype to flammable gas, smoke, flames, or hazardous landfill environments during ordinary development and testing.


## 15. Conclusion

The Smart Landfill Gas Monitoring System demonstrates how IoT technology can be used to collect, display, and monitor environmental sensor data.

The project combines ESP32-based processing, gas-sensor response monitoring, temperature and humidity measurement, an LCD interface, a local web dashboard, and prototype alert indicators.

The successful soldering of the ESP32 and sensors onto a PCB represents an important step towards a more permanent and organized hardware prototype. Further electrical inspection, functional testing, and sensor validation will help establish the reliability and capabilities of the completed system.

## 16. License

This project is released under the MIT License.

---

**Project:** Smart Landfill Gas Monitoring System  
**Controller:** ESP32-WROOM-32  
**IDE:** Arduino IDE 2.3.6  
**Hardware assembly:** Soldered PCB prototype  
**Dashboard:** Local Wi-Fi web interface  
**Project status:** PCB assembly completed; full integrated testing pending.

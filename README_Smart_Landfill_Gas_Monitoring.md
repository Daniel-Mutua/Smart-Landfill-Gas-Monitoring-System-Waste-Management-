# Smart Landfill Gas Monitoring System

An ESP32-based IoT prototype for monitoring landfill-site environmental
conditions, observing gas-sensor readings, recording trends, and issuing
local alerts when configured thresholds are exceeded.

> **Important sensor limitation:** The MQ-2 is a broad
> combustible-gas/smoke sensor. It can respond to methane, but it is
> **not a selective methane instrument and it does not measure carbon
> dioxide (CO₂)**. Do not label MQ-2 readings as CO₂ concentration or as
> certified methane ppm. For meaningful methane and CO₂ measurements,
> use suitable calibrated, gas-specific sensors (for example, an NDIR
> CO₂ sensor and an appropriate methane sensor). This prototype is for
> educational monitoring, not life-safety or regulatory decisions.

## 1. Project overview

Landfills can release gases as organic waste decomposes. Monitoring
environmental conditions can help identify changing trends and prompt
further investigation. This project uses an ESP32 to collect readings
from a gas sensor and a temperature/humidity sensor, display or transmit
the data over a network, and activate visual and audible alerts when
configured limits are crossed.

### Main objectives

-   Collect and observe combustible-gas response from an MQ-2 sensor.
-   Measure ambient temperature and relative humidity using a DHT22 (or
    compatible sensor).
-   Provide local warning indications using a buzzer and LEDs.
-   Send readings to a local dashboard or remote monitoring endpoint
    over Wi-Fi.
-   Keep a timestamped record of readings so trends can be reviewed.
-   Provide an extensible platform for adding calibrated methane and CO₂
    sensors.

## 2. Hardware requirements

  --------------------------------------------------------------------------
  Component                                 Quantity Purpose / notes
  --------------------- ---------------------------- -----------------------
  ESP32 development                                1 Main controller;
  board                                              includes Wi-Fi on most
                                                     ESP32-WROOM-32 boards

  MQ-2 gas sensor                                  1 Broad
  module                                             combustible-gas/smoke
                                                     response; not a CO₂
                                                     sensor

  Temperature and                                  1 Measures ambient
  humidity sensor                                    temperature and
  (DHT22)                                            relative humidity

  GSM module or Wi-Fi                              1 Wi-Fi is built into the
  connectivity                                       ESP32; an external GSM
                                                     module is optional if
                                                     cellular connectivity
                                                     is required

  Buzzer                                           1 Audible local alert

  Red LED                                          1 Warning / threshold
                                                     exceeded

  Green LED                                        1 Normal operating
                                                     indication

  Resistors, jumper                        As needed Connections and LED
  wires and breadboard                               current limiting;
                                                     voltage conditioning
                                                     may be required

  Enclosure                                        1 Protects electronics;
                                                     sensor openings and
                                                     ventilation must not
                                                     obstruct gas exposure
  --------------------------------------------------------------------------

**Additional recommended items:** suitable power supply, LED
current-limiting resistors, a voltage divider or logic-level interface
for the MQ-2 analog output, and a calibrated reference instrument for
validation.

## 3. System architecture

``` text
        MQ-2 gas sensor ─────┐
                             │
        DHT22 sensor ────────┤
                             ▼
                       ESP32 controller
                         │     │
              ┌──────────┘     └──────────────┐
              ▼                               ▼
       Local indicators                 Wi-Fi / optional GSM
       - Buzzer                              │
       - Red LED                             ▼
       - Green LED                    Dashboard / data store
                                              │
                                              ▼
                                      Trend review / alerts
```

The ESP32 reads the sensors, evaluates configured warning thresholds,
controls the local indicators, and transmits readings when network
connectivity is available.

## 4. Suggested wiring reference

The following is an example pin assignment for an ESP32-WROOM-32.
Confirm the pin labels on your particular board before wiring.

  -----------------------------------------------------------------------
  Module / signal         ESP32 connection        Notes
  ----------------------- ----------------------- -----------------------
  MQ-2 VCC                External 5 V supply     MQ-2 heater/module
                                                  commonly requires 5 V;
                                                  check your module
                                                  specification

  MQ-2 GND                GND                     Grounds must be common

  MQ-2 AO                 GPIO 34 through a       **Never assume the
                          suitable voltage        analog output is 3.3 V
                          divider / level         safe.** A 5 V-powered
                          interface               module may output a
                                                  voltage above the ESP32
                                                  ADC limit

  DHT22 VCC               3.3 V                   Check the exact
                                                  sensor/module
                                                  requirements

  DHT22 DATA              GPIO 4                  For a bare 4-pin DHT22,
                                                  add a suitable pull-up
                                                  resistor between DATA
                                                  and VCC; many 3-pin
                                                  modules already include
                                                  one

  DHT22 GND               GND                     Common ground

  Red LED anode           GPIO 26 through a       LED cathode to GND
                          current-limiting        
                          resistor                

  Green LED anode         GPIO 27 through a       LED cathode to GND
                          current-limiting        
                          resistor                

  Buzzer signal           GPIO 25                 Use a transistor driver
                                                  if the buzzer current
                                                  exceeds what a GPIO can
                                                  safely supply; observe
                                                  buzzer polarity/type
  -----------------------------------------------------------------------

### Wiring and electrical cautions

-   Do not power the MQ-2 heater from an ESP32 GPIO pin. Use a suitable
    regulated supply capable of providing the module's required current.
-   Connect the grounds of the ESP32 and sensor supply together where
    the circuit requires a shared reference.
-   Protect the ESP32 ADC input. Use a correctly calculated divider or
    level-shifting interface and verify the voltage with a multimeter
    before connecting GPIO 34.
-   Do not connect 5 V signals directly to ESP32 GPIO pins.
-   Use a resistor in series with each LED.
-   Check whether your buzzer is an active or passive type. A passive
    buzzer may need a tone/PWM signal; a higher-current buzzer needs a
    driver.
-   Keep the electronics away from moisture, corrosive landfill gases,
    heat, and any potentially hazardous atmosphere. The prototype
    enclosure is not an explosion-proof enclosure.

## 5. Software and development environment

Recommended development environment:

-   Arduino IDE 2.x
-   ESP32 board support package for Arduino
-   DHT sensor library compatible with the selected DHT22
-   Wi-Fi library supplied with the ESP32 Arduino core
-   A dashboard/data-storage service or a local server, if remote
    logging is enabled

### Initial setup

1.  Install Arduino IDE.
2.  In Boards Manager, install the **esp32** platform by Espressif
    Systems.
3.  Select the board matching your hardware (for example, **ESP32 Dev
    Module** if an exact board profile is unavailable).
4.  Connect the ESP32 using a data-capable USB cable and select its
    serial port.
5.  Install a DHT sensor library and its required dependency through
    Library Manager.
6.  Upload a simple sensor test before combining all modules.
7.  Add Wi-Fi credentials and dashboard settings only in a local
    configuration file; do not commit passwords, tokens, or private keys
    to a public repository.

## 6. Functional operation

A typical firmware cycle should:

1.  Read the MQ-2 analog output.
2.  Read temperature and humidity from the DHT22.
3.  Check sensor-read validity and flag missing or implausible readings.
4.  Compare readings against configurable project warning thresholds.
5.  Update the LEDs and buzzer according to the current state.
6.  Send readings and device status to the dashboard when connectivity
    is available.
7.  Store timestamped readings for later trend analysis.
8.  Continue local sensing and alerting if the network is unavailable.

### Alert-state concept

  -----------------------------------------------------------------------
  State                   Example indication      Meaning
  ----------------------- ----------------------- -----------------------
  Normal                  Green LED on; buzzer    Readings are within the
                          off                     configured prototype
                                                  range

  Warning                 Red LED on; buzzer      A configured threshold
                          pattern                 has been crossed

  Sensor / system fault   Distinct blink or fault A sensor read failed,
                          message                 data is stale, or the
                                                  device has a
                                                  connectivity/power
                                                  issue
  -----------------------------------------------------------------------

Threshold values must be selected and validated for the actual sensor,
installation, and intended purpose. MQ-2 raw ADC values are not
universal gas concentrations. Do not copy a threshold from another
project and treat it as a safe/unsafe exposure limit.

## 7. Data logging and dashboard

Recommended fields for each recorded sample:

  -----------------------------------------------------------------------
  Field                               Description
  ----------------------------------- -----------------------------------
  timestamp                           Date and time of the sample

  device_id                           Unique identifier for the
                                      monitoring unit

  mq2_raw                             Raw ADC reading (clearly identified
                                      as a sensor response, not ppm)

  temperature_c                       DHT22 temperature in degrees
                                      Celsius

  humidity_percent                    DHT22 relative humidity percentage

  alert_state                         Normal, warning, or fault

  network_status                      Connected / disconnected

  sensor_status                       Valid / read error
  -----------------------------------------------------------------------

A dashboard can display live readings, recent alert history, device
connectivity, and time-series charts. If Wi-Fi is used, the ESP32 can
send data to a local server on the same network. A GSM module is an
optional alternative for installations without Wi-Fi; its exact wiring
and software depend on the selected module and cellular network.

## 8. Testing checklist

-   [ ] ESP32 uploads and reports to the Serial Monitor.
-   [ ] DHT22 returns plausible temperature and humidity readings.
-   [ ] MQ-2 module powers up according to its datasheet and produces a
    changing raw response during controlled testing.
-   [ ] MQ-2 analog voltage is confirmed to remain within the ESP32 ADC
    input range.
-   [ ] Red and green LEDs operate through their resistors.
-   [ ] Buzzer operates using an appropriate driver, if required.
-   [ ] Threshold changes take effect as expected.
-   [ ] Sensor errors are detected and shown as faults rather than
    silently treated as normal.
-   [ ] Wi-Fi reconnection is handled without stopping local monitoring.
-   [ ] Data records include timestamps and device status.
-   [ ] The system behaves predictably after a restart or temporary
    power/network interruption.

Do not deliberately release methane or other combustible gas to test the
device. Use safe, manufacturer-approved test methods and a controlled
environment.

## 9. Limitations and future improvements

### Current prototype limitations

-   MQ-2 is cross-sensitive and affected by factors such as warm-up,
    temperature, humidity, sensor age, and other gases.
-   MQ-2 does not provide a reliable, selective CO₂ measurement.
-   Raw ADC values are not equivalent to calibrated ppm.
-   Wi-Fi availability may be limited at remote landfill locations.
-   A hobby prototype is not certified for hazardous or explosive
    atmospheres and must not be used as the sole safety alarm.

### Recommended future improvements

-   Add a calibrated methane sensor suitable for the expected
    concentration range.
-   Add an NDIR CO₂ sensor for actual carbon dioxide measurement.
-   Add sensor calibration, diagnostics, and periodic maintenance
    records.
-   Add secure device authentication and encrypted data transport.
-   Add offline buffering so data is retained during network outages.
-   Add GPS/location metadata where appropriate and safe.
-   Add a solar/battery power subsystem for remote deployment.
-   Use an industrial, appropriately certified enclosure and
    installation design for any real landfill deployment.
-   Compare sensor readings with calibrated reference equipment and
    document uncertainty.

## 10. Safety notice

This project is an educational prototype. It is **not** a certified gas
detector, occupational exposure monitor, fire/explosion protection
system, or substitute for professional landfill gas monitoring. Landfill
gas can create serious health, fire, and explosion hazards. Real-site
deployment requires a qualified safety/environmental professional,
appropriate certified instruments, site-specific risk assessment, and
compliance with applicable standards and regulations. Never enter a
landfill gas hazard area or rely on this prototype to decide whether an
area is safe.

## 11. Repository structure

A suggested repository layout:

``` text
smart-landfill-gas-monitoring/
├── README.md
├── firmware/
│   └── smart_landfill_monitor/
│       └── smart_landfill_monitor.ino
├── docs/
│   ├── system-architecture.md
│   ├── wiring-diagram.png
│   └── test-plan.md
├── dashboard/
│   └── README.md
├── data/
│   └── sample-readings.csv
└── images/
    └── project-prototype.jpg
```

Do not upload Wi-Fi passwords, API keys, SIM credentials, or other
secrets to the repository.

## 12. Project status

**Stage:** Project specification and hardware planning.

Update this section as the build progresses:

-   [ ] Hardware assembled
-   [ ] Sensor readings tested individually
-   [ ] Local buzzer and LED alerts implemented
-   [ ] Wi-Fi data transmission implemented
-   [ ] Dashboard and data logging implemented
-   [ ] Threshold and fault handling tested
-   [ ] Documentation, wiring diagram, and demonstration completed

## 13. License

Choose a license before publishing the repository. If this is an
academic or institutional project, confirm any ownership or licensing
requirements with the relevant institution.

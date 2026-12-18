# EQSP32 Library

The EQSP32 library provides a comprehensive suite of functionalities for the EQSP32,
an IIoT (Industrial Internet of Things) controller based on the ESP32S3.
This library enables easy interaction with the hardware's digital and analog pins,
power supply monitoring, buzzer control, serial communication, and MQTT integrations like Home Assistant, Node-RED, etc.,
facilitating the rapid development and deployment of IIoT solutions.

## Library versions and Arduino-ESP32 cores

Each library version is built for one Arduino-ESP32 core. Check the core before you update.

| Library | Version | Arduino-ESP32 core | RadioLib |
| --- | --- | --- | --- |
| EQSP32 | 2.0.0 | 3.3.12 | 7.7.x |
| EQSP32_Lite | 2.0.0 | 3.3.12 | not needed |
| EQSP32 | 1.6.x | 2.0.17 | 7.7.x |

- A build on another core stops with a message that says which core to install.
- In the Arduino IDE, Update always offers the newest version. If you stay on core 2.0.17, select 1.6.x in the version list of the Library Manager.

### EQSP32 or EQSP32_Lite

- **EQSP32** is the complete library: the hardware, plus the managed IoT (Wi-Fi provisioning with EQConnect, MQTT, OTA, EQMonitor) and LoRa.
- **EQSP32_Lite** is hardware only: local and expansion I/O, power sensing, serial and RS485, Ethernet and the local time. It has none of the library's Wi-Fi, Bluetooth, MQTT, OTA, web or LoRa code, so your program keeps that RAM for its own networking. EQConnect and EQMonitor do not see a Lite unit. Include it with `#include <EQSP32_Lite.h>`.

## Features

- **Configurable from EQConnect**: WiFi (provisioning) setup and other imporant high-level user parameters (like timezone, account email, etc.) may be configured from EQConnect mobile app.
- **MQTT**: Transparently creates interfacing entities for integrating EQSP32 with MQTT solutions like Home Assistant, Node-RED, etc..
- **Pin Configuration**: Easily configure digital inputs, analog inputs, temperature inputs, PWM outputs, relays, and more.
- **Custom pin handling**: User may take control of any of the I/O and communication pins, to be used with third party or custom libraries.
- **Non-Blocking Dual-Core Code Execution**: Ensures that the EQ supervisor tasks are executed in a non-blocking manner, ideal for real-time applications.
- **Power Supply Monitoring**: Monitor input and output voltage levels in real-time.
- **Buzzer Control**: Activate a buzzer with a specified frequency.
- **Ethernet**: The library starts Ethernet with the core's own Ethernet driver, so it is a standard network interface: the core's network clients use it and `Network.onEvent()` receives its events.

## Installation

The EQSP32 library 2.0.0 needs the Arduino-ESP32 core **3.3.12**. In the Arduino IDE, go to Tools > Board > Boards Manager..., search for **esp32** (by Espressif Systems) and install version 3.3.12.

The EQSP32 library needs the **RadioLib** library, version **7.7.x**. Without RadioLib, the build stops with `RadioLib.h: No such file or directory`.

The EQSP32 library is built with RadioLib 7.7.1. Keep RadioLib at 7.7.x: with another version (7.8 or newer) the onboard LoRa radio may not work. Programs that do not use LoRa are not affected.

### From the Arduino IDE Library Manager

1. In your Arduino IDE, go to Sketch > Include Library > Manage Libraries... and search for **EQSP32**.
2. Click Install. When the IDE asks to install the missing dependencies, click **Install all**. This installs RadioLib 7.7.x with the EQSP32 library.

### From a .ZIP file

1. Download the latest release of the EQSP32 library from the GitHub repository.
2. In your Arduino IDE, go to Sketch > Include Library > Add .ZIP Library... and select the downloaded file.
3. A .ZIP install does not add RadioLib. Go to Sketch > Include Library > Manage Libraries..., search for **RadioLib**, select version **7.7.1** and click Install.
4. Restart the Arduino IDE to see the library in the list of available libraries.

### PlatformIO

The official PlatformIO platform `espressif32` has no Arduino-ESP32 core 3 yet. Use the pioarduino platform:

```ini
[env:eqsp32]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.312-1/platform-espressif32.zip
board = esp32-s3-devkitc-1
framework = arduino
lib_deps =
    erqos/EQSP32
    jgromes/RadioLib @ ~7.7.1
build_flags = -lEQSP32
```

- `build_flags = -lEQSP32` is required: PlatformIO does not link a precompiled library by itself. The Arduino IDE links it without this line.
- For EQSP32_Lite, use `erqos/EQSP32_Lite` in `lib_deps` and leave out RadioLib. The `-lEQSP32` line stays the same.
- To use a downloaded .zip, put `file://<path>/<file>.zip` in `lib_deps` instead of the library name.

## Quick Start Guide

### Initialization

```cpp
#include "EQSP32.h"

EQSP32 eqsp32;

void setup()
{
    	eqsp32.begin(true);	// Enable system messages
}

void loop()
{
    	delay(1000);
}

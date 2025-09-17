template_esp32_project

A template project for ESP32 board development using the Arduino CLI environment. This template is designed for ESP32-based boards, not Arduino hardware.

The loop in place already takes care of 2 things
* Scheduling tasks ( for instance polling task on GPIos)
* Processing events . Tasks use events for communication.

If either an event subscriber or a task should take some time , it has to be executed in a thread an post an event as a result.
However event bus is not thread safe at the time of writing this documentation so you have to write your own mutex that will
be used for both eventbus.fire() and eventbus.dispatch()

If you are not dealing with threads yet and just do reasonably little time consuming processing then its all fine.

🛠️ Features

Arduino CLI Environment: Utilizes the Arduino CLI for project setup and management.

ESP32-S3 Support: Tested with ESP32-WROOM-S3-1 (Freenove).

Modular Components:

EventBus.h: Event bus system for inter-component communication.

Scheduler.h: Task scheduling utilities.

Sensor.h: Sensor abstraction layer.

ArduinoLog.h & .cpp: Logging utilities for debugging.

CMake Integration: Includes a CMakeLists.txt for advanced build configurations.

Arduino Sketch: A basic template_esp32_project.ino to get started quickly.

Configuration Files:

sketch.yaml: Project metadata and configuration.

arduino-cli: CLI configuration for board and library management.

📦 Hardware Compatibility

This template has been tested with the following hardware:

ESP32-WROOM-S3-1 (Freenove)

Chip: ESP32-S3 (QFN56, revision v0.2)

Features: WiFi, BLE, Embedded PSRAM 8MB

🚀 Getting Started

Clone the Repository:

Template project for ESP32 board development using the Arduino CLI environment
( We are not using Arduino hardware though !)

Tested with the following hardware

    ESP32-WROOM-S3-1 ( Freenove )

    Detecting chip type... ESP32-S3
    Chip is ESP32-S3 (QFN56) (revision v0.2)
    Features: WiFi, BLE, Embedded PSRAM 8MB (AP_3v3)
    Crystal is 40MHz
    MAC: d8:3b:da:aa:b6:88
    Uploading stub...
    Running stub...
    Stub running...
    Manufacturer: c8
    Device: 4017
    Detected flash size: 8MB
    Flash type set in eFuse: quad (4 data lines)
    Flash voltage set by eFuse to 3.3V
    Hard resetting via RTS pin...

Tested with the following software

    Linux Mint 64bit Os

Checking board USB connection
    
    > arduino-cli board list

        Port         Protocol Type              Board Name FQBN Core
        /dev/ttyUSB0 serial   Serial Port (USB) Unknown

Install additional boards

    > arduino-cli core update-index

    > arduino-cli core install esp32:esp32

    > arduino-cli board listall

Install libraries

     > arduino-cli lib install "ArduinoJson"

Deploy app:

    > cd /philippe/dev/projects/esp32_c_camera_s3_wroom
    > arduino-cli compile \
        --fqbn esp32:esp32:esp32s3:PSRAM=opi \
        --build-property build.extra_flags="-DBOARD_HAS_PSRAM=1" \
        --upload \
        --port /dev/ttyCH343USB0 \
        ../esp32_c_camera_s3_wroom

Monitor app:

    > arduino-cli monitor -p /dev/ttyCH343USB0 -c baudrate=115200

Erase flash

    > esptool.py --port /dev/ttyCH343USB0 erase_flash

Provided under Apache 2.0 license by Philippe Perez contact@philippe-perez.com


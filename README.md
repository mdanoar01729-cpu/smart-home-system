# smart-home-system
ESP32 smart home with automatic water pump, light, door and fan control
# Smart Home System

ESP32-based home automation using four sensors to control a water pump,
light, door and fan.

![Project setup](Smart Home  demonstration.jpg)

## Features
- Pump turns on at 15 cm or more (low water) and off at 5 cm or less (full)
- Light turns on when it is dark
- Door opens when the IR sensor detects an object
- Fan turns on when motion is detected

## Block Diagram
![Block diagram](Smart home Funtinal block.jpg)

## Pin Connections
| Component | ESP32 Pin |
|---|---|
| Ultrasonic Trig / Echo | GPIO 5 / GPIO 18 |
| Pump relay | GPIO 27 |
| LDR | GPIO 34 |
| Light relay | GPIO 26 |
| IR sensor | GPIO 14 |
| Door servo | GPIO 13 |
| PIR sensor | GPIO 12 |
| Fan relay | GPIO 25 |

## How to Run
1. Install ESP32 board support and the `ESP32Servo` library in Arduino IDE
2. Open `SmartHome_IDE_ESP32/SmartHome_IDE_ESP32.ino`
3. Select your ESP32 board and port, then click Upload
4. Open Serial Monitor at 115200 baud

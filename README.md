# Arduino Nano SPI Slave Example

This project configures an Arduino Nano as an SPI slave to communicate with a master device (e.g., NVIDIA Jetson Xavier NX). The Arduino sends a regularly updated counter value to the master when queried and controls an LED based on data received from the master.

## Overview
- **Purpose**: Demonstrate SPI communication with Arduino Nano as a slave, sending data (e.g., a counter or sensor value) to a master device.
- **Functionality**: The Arduino updates a counter every second (simulating sensor data) and sends it to the master via SPI. It also toggles an LED based on commands from the master.
- **Target Audience**: Developers integrating Arduino Nano with a master device like Jetson Xavier NX for SPI communication.

## Hardware Requirements
- Arduino Nano
- Master device (e.g., Jetson Xavier NX)
- Jumper wires
- (Optional) LED and 220Ω resistor for visual feedback

## Pin Connections
The Arduino Nano uses the following pins for SPI communication:

| Arduino Nano Pin | Function        | Description                                      | Connection to Master (e.g., Jetson) |
|------------------|-----------------|--------------------------------------------------|-------------------------------------|
| D10              | SS (Slave Select) | Enables/disables the Arduino as SPI slave      | Connect to master's CS pin (e.g., Jetson Pin 24 for SPI1 CS0) |
| D11              | MOSI            | Receives data from the master                   | Connect to master's MOSI (e.g., Jetson Pin 19 for SPI1 MOSI) |
| D12              | MISO            | Sends data to the master                        | Connect to master's MISO (e.g., Jetson Pin 21 for SPI1 MISO) |
| D13              | SCK (Clock)     | Receives clock signal from the master           | Connect to master's SCK (e.g., Jetson Pin 23 for SPI1 SCK) |
| GND              | Ground          | Common ground for stable communication          | Connect to master's GND             |
| D7               | LED (Optional)  | Controlled based on data received from master   | Connect to LED with 220Ω resistor to GND |

**Note**: Ensure a common ground between Arduino and the master device to avoid communication issues.

## Setup Instructions
1. **Upload Code**: Load the `spi_slave_arduino_nano.ino` code onto the Arduino Nano using the Arduino IDE.
2. **Connect Hardware**:
   - Wire the Arduino Nano to the master device as per the pin connections table.
   - If using an LED, connect it to Arduino Pin D7 with a 220Ω resistor to ground.
3. **Configure Master** (e.g., Jetson Xavier NX):
   - Enable SPI on the Jetson using Jetson-IO (`sudo /opt/nvidia/jetson-io/jetson-io.py`), select SPI1, and reboot.
   - Use a library like `spidev` in Python to configure the Jetson as an SPI master.
4. **Test Communication**:
   - The Arduino updates a counter every second and sends it when queried.
   - The master can send `1` to turn the LED on or `0` to turn it off.

## Example Master Code (Python for Jetson)
Below is a simple Python script to run on the Jetson Xavier NX as the SPI master:

```python
import spidev
import time

spi = spidev.SpiDev()
spi.open(0, 0)  # SPI bus 0, device 0
spi.max_speed_hz = 1000000  # 1 MHz

while True:
    resp = spi.xfer2([1])  # Send 1 (turn LED on), receive data from Arduino
    print("Received data:", resp[0])
    time.sleep(1)  # Query every second
```

## Usage
- The Arduino acts as an SPI slave, responding to master queries with the current counter value (0-255, incremented every second).
- Replace the counter with sensor data (e.g., temperature, light) in the `loop()` function for real-world applications.
- The LED on Pin D7 provides visual feedback based on master commands (optional).

## Debugging
- Open the Arduino Serial Monitor (115200 baud) to view the counter value and LED state.
- Ensure SPI pins are correctly connected and the master is configured to use the same SPI mode (default: Mode 0).

## Notes
- This example assumes the master queries the Arduino regularly (e.g., every second) to achieve "regular data sending."
- If you want the Arduino to act as the SPI master, modify the code accordingly and reconfigure the Jetson as a slave (less common due to Jetson's complexity in slave mode).
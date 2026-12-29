# Smart Retail Inventory
ESP32 and HX711 load-cell prototype for estimating stock of identical products.

![Wiring overview](hardware/circuit-diagram.svg)

## Components Required

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | ESP32 DevKit | Controller |
| 1 | HX711 breakout, 3.3 V logic compatible | Load-cell ADC |
| 1 | Load cell rated for expected platform weight | Weight sensing |
| 1 | LED and 330 Ω resistor | Low-stock indication |
| 1 | Known calibration mass | Calibration reference |
| 1 | Load-cell mounting platform | Weighing fixture |
| 1 | USB cable / suitable USB power supply | Board power and programming |
| As needed | Breadboard and jumper wires | Low-voltage bench connections |

## Features
Weight smoothing, estimated unit count, low-stock LED, serial reporting and HX711 readiness timeout.

## Setup
Install the Bogde HX711 library in Arduino IDE. Open [SmartRetail.ino](SmartRetail/SmartRetail.ino), select your ESP32 board and follow [wiring](hardware/connections.md). Serial Monitor: 115200 baud, newline ending. Empty platform and send t; place a known mass (e.g. 500 g) and send c 500. Set ITEM_G to measured unit mass. Calibration is RAM-only and must be repeated after reboot.

## Limitations
100 g item mass and three-unit low-stock threshold are examples. Count is an estimate for identical products, not SKU identification. Calibration uses single readings; verify with reference weights. No cloud dashboard or customer tracking. Timeout does not detect every load-cell fault. Compilation and hardware testing pending.

Author: Sivasahoo

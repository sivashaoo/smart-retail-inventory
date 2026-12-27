# Smart Retail Inventory
ESP32 and HX711 load-cell prototype for estimating stock of identical products.

![Wiring overview](hardware/circuit-diagram.svg)

## Features
Weight smoothing, estimated unit count, low-stock LED, serial reporting and HX711 readiness timeout.

## Setup
Install the Bogde HX711 library in Arduino IDE. Open [SmartRetail.ino](SmartRetail/SmartRetail.ino), select your ESP32 board and follow [wiring](hardware/connections.md). Serial Monitor: 115200 baud, newline ending. Empty platform and send t; place a known mass (e.g. 500 g) and send c 500. Set ITEM_G to measured unit mass. Calibration is RAM-only and must be repeated after reboot.

## Limitations
100 g item mass and three-unit low-stock threshold are examples. Count is an estimate for identical products, not SKU identification. Calibration uses single readings; verify with reference weights. No cloud dashboard or customer tracking. Timeout does not detect every load-cell fault. Compilation and hardware testing pending.

Author: Sivasahoo

# Wiring
| Component | ESP32 DevKit |
|---|---|
| HX711 DOUT | GPIO19 |
| HX711 SCK | GPIO18 |
| HX711 logic supply | 3.3 V compatible breakout |
| HX711 GND | GND |
| LED anode | GPIO2 through 330 Ω |
| LED cathode | GND |
| Load cell | HX711 E+/E-/A+/A- per datasheets |

Verify breakout supply and excitation requirements. ESP32 inputs are not 5 V tolerant. Use a compatible breakout or level shifting. GPIO2 is a boot strapping pin; if external LED interferes with boot, disconnect it and select a suitable spare GPIO in firmware. Mount load cell correctly and do not exceed its rated capacity.

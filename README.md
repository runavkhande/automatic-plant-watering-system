# Automatic Plant Watering System

A group project prototype that monitors soil moisture and switches a water pump through an Arduino Uno and relay module.

## How it works

The soil moisture probe feeds a comparator module. Its digital output is read by the Arduino. When the output indicates dry soil, the Arduino energizes the relay and runs the pump. When the sensor indicates adequate moisture, the relay is switched off. The starter sketch includes a maximum pump run time as a basic fail-safe.

## Hardware shown in the supplied circuit

- Arduino Uno
- Soil moisture probe and comparator module
- 5 V relay module
- DC water pump and tubing
- Jumper wires and a suitable pump power supply

## Wiring represented by the supplied diagram

See [the wiring diagram](assets/wiring-diagram.jpg).

| Signal | Arduino connection |
| --- | --- |
| Moisture module digital output (DO) | D6 |
| Relay module input (IN) | D3 |
| Sensor and relay logic supply | 5 V and GND, as supported by the modules |

The diagram does not fully specify pump supply wiring. Follow the pump and relay module ratings and use an appropriate separate supply for the pump. Do not power a pump from an Arduino I/O pin.

## Arduino sketch

The presentation files describe the system but do not include its firmware. The sketch in `arduino/automatic_plant_watering_system/` is a reconstructed starter implementation based on the supplied diagram; it is not claimed to be the original project code.

Before connecting the pump:

1. Open the sketch in Arduino IDE and select **Arduino Uno** and the correct port.
2. Test the sensor output in dry and wet soil using Serial Monitor at 9600 baud.
3. Set `DRY_STATE` to the observed digital output level for dry soil.
4. Confirm whether the relay board is active LOW or active HIGH, then set `RELAY_ON_STATE`.
5. Test the relay without the pump first, and adjust `MAX_PUMP_RUN_MS` for your setup.

The threshold is adjusted using the potentiometer on the sensor module. Digital sensor modules can vary in output polarity and sensitivity, so calibrate the actual module.

## Project scope note

The presentations mention GSM status messages, while the supplied circuit diagram shows no GSM module. The wiring and starter sketch here cover moisture sensing and pump control only. GSM messaging is not included because the provided materials do not specify its hardware connections or firmware.

## Team and source materials

This is presented as a group project (Group 15). The repository omits student names, enrollment numbers, and the supplied Word report because that report is for a different GPS child safety project. The presentations also contain identifying student details and are not copied into this public repository.

## Safety

Keep water away from exposed electronics. Use a relay and power supply rated for the pump, insulate connections, and have the finished setup checked before use. This educational prototype is not a certified irrigation controller.


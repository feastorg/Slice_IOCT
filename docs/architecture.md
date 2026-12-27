---
title: "Architecture Overview"
description: "High-level architecture: electrical, firmware, and mechanical design notes."
---

Overview of the electrical, firmware, and mechanical design of this Slice.

## Rough Plan for SLC_IOCT

TODO: remove this and disperse relevant info into appropriate sections below as they are fleshed out.

**Goal / Description:**

- Create a slice for rugged **digital I/O** control in industrial or field settings.
- Interface directly with **24 V sensors and actuators**.
- Mimics a simple **PLC-style I/O module** for the BREADS system.
- Prioritize **input protection**, reliable switching, and compatibility with common field devices.

**Design Plan:**

- 4–8 opto-isolated digital inputs (24 V-compatible)
- 4–8 protected digital outputs using onboard SSR relays
- TVS protection, flyback diodes for inductive loads

**Applications:**

- Switches, proximity sensors, and relays in automation systems
- Basic on/off control of 24 V field devices
- Rugged I/O for robotics, process control, or lab automation

## 🧠 Purpose

<!-- Briefly describe the function of the Slice -->

This Slice is designed to be a rugged digital input and output slice that can interface directly with 24V industrial sensors and actuators. It mimics a PLC-style IO module for the BREADS system. It prioritizes input protection, reliable switching, and compatibility with common field devices.

## 🔌 Interfaces

| Signal | Connector | Direction | Voltage | Notes |
| --- | --- | --- | --- | --- |
| IN1–IN4 | J3 (`INx+`, `INx-`, `GND` per channel) | Input | 12–30 V | Optocoupler; OFF below ~7 V, ON from 11 V. The `GND` terminals also return wet-contact loads |
| OUT1–OUT4 | J2 (`OUTx-`, `OUTx+`, `VF` per channel) | Output | ≤30 V DC | Photo-MOSFET relay, 0.7 A, TVS across each |
| +24 V in, 0 V | J1 pins 1–2 | Power in | 24 V (≤30 V) | TVS. A P-FET blocks a reversed supply only if its 0 V is not joined to the Loaf's ground: fuse the supply's + lead, 3 A |
| VFIELD source | JP1 | — | — | 1–2 external 24 V, 2 A total; 2–3 bus 12 V through F1 and D17, 1.2 A total |
| E-stop | Bus pin 6 | Input | 5 V = run | 1k in, 100k pull-down, buffered by U10 (74LVC1G17) to ESTOP_OK; low turns every output off (Q2). JP6 BENCH (open in a Loaf) pulls it high on the bench |

## 🪛 MCU Pin Mapping

| MCU Pin | Function | Net | Notes |
| --- | --- | --- | --- |
| D9 | IN1 | IN1 | High when the input is on |
| D8 | IN2 | IN2 | |
| D7 | IN3 | IN3 | |
| D6 | IN4 | IN4 | |
| A0 | OUT1 | OUT1 | High switches the relay on |
| A1 | OUT2 | OUT2 | |
| A2 | OUT3 | OUT3 | |
| A3 | OUT4 | OUT4 | |
| D2 | E-stop | ESTOP_OK via R16 (1 k) | Buffered line; low = stop; read without the internal pull-up |
| D5 | Status LED | LED | WS2812B data |
| A4, A5 | I²C | via JP2–JP3 | Solder jumpers JP2–JP5, bridged by default; cut one to isolate that bus line |

### DUMP

- Supported MCU boards: **5 V boards in the Nano format only.** The inputs drive
  D6-D9 to 5 V and the status LED needs a 5 V data line, so a 3.3 V board (Nano
  ESP32, Nano RP2040 Connect, STM32 Nucleo-32) can be damaged.
  - Arduino Nano (ATmega328P)
  - Arduino Nano Every (ATmega4809)

## 🔋 Power Domains

- Logic: 5 V from the AP63205 buck on the bus 12 V, through D19 (B340A). D19 keeps the Nano's USB
  power off the bus. The divider that switches the buck on and off (R23, R24) sits on the bus side of
  it, so the voltages at which it starts and stops do not depend on the diode.
- Field: VFIELD, from the external 24 V on J1 (2 A total) or the bus
  12 V (1.2 A total, through F1 and D17), chosen with JP1.

## 🧩 Mechanical

- Mounting pattern: ...
- Dimensions: ...
- Notes: ...

---

<!-- Optional: Add block diagrams or images under docs/assets/ -->

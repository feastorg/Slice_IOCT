---
title: "Testing Instructions"
description: "Hardware and firmware testing checklist and procedures."
---

Testing procedures for this Slice. Covers manual validation and optional automated checks.

## ✅ Hardware Checklist

- [ ] Visual inspection (solder joints, polarity, orientation)
- [ ] No shorts across power rails
- [ ] All headers and connectors populated

## ⚡ Power-On Verification

1. Apply logic power (e.g., 5V).
2. Confirm LED heartbeat (if present).
3. Measure voltage rails at test points.
4. With this Slice alone on the Loaf and nothing on its outputs: USB in, then switch the 12 V on, with
   an oscilloscope on +5V. The peak stays under 5.5 V. This once: normally switch the Loaf on first.

## 📟 Functional Tests

| Test        | Method                            | Expected Result                     |
| ----------- | --------------------------------- | ----------------------------------- |
| UART output | Connect USB-Serial, open terminal | Data output at expected baud rate   |
| Input test  | Drive digital input               | MCU registers or reacts accordingly |
| Output test | Scope or multimeter at output     | Output toggles or changes as coded  |

## r2 Checks

Each checks a change made in r2 ([revision plan](revision-r2.md)).

| Test | Method | Expected result |
| --- | --- | --- |
| Input threshold | Sweep `IN1+` to `IN1-` from 0 to 30 V; read D9 | Low below ~7 V, high from 11 V; repeat for IN2–IN4 |
| Reversed input | Apply 24 V with `IN1+` negative | No damage; D9 stays low |
| Input resistor heat | 30 V on an input for 10 min, then reversed for 10 min | R3/R5/R7/R9 (0.18 W, 0.30 W reversed) and R19-R22 (0.24 W) warm, not hot; all are 0.5 W |
| Two-wire sensor leakage | 1.5 mA from a current source into `IN1+` | D9 low; 5.5 to 6.2 V across the input |
| E-stop interlock | Outputs on, then pull bus pin 6 low | All four relays open; firmware still reads D2 low |
| E-stop open line | Outputs on, then unplug the bus E-stop (pin 6 floating) | All four relays open; D2 reads low |
| BENCH link | Off the Loaf, bridge JP6 | ESTOP_OK high; outputs follow A0–A3 |
| Field supply reversed | Its 0 V joined to nothing else, not to the Loaf's supply or a laptop. Current limit 100 mA. Reverse the 24 V supply on J1 | Nothing conducts, no damage; C8 sees no reverse voltage |
| VFIELD source | JP1 on 1–2, then 2–3 | `VF` terminals at the J1 supply, then at about 11.7 V |
| Short on VF from the bus | JP1 on 2–3, bus supply limited to 6 A, short `VF` to `GND` | F1 trips within seconds and resets after a minute without supply. Then repeat "Supply on VF by mistake" |
| Bus feed at its limit | JP1 on 2–3, 1.2 A from `VF`, closed case, until it settles; then 2.5 A | D17 under 80 °C at 1.2 A; F1 trips at 2.5 A before D17 passes 150 °C |
| Supply on VF by mistake | Board cold (D17 leaks milliamperes when hot). JP1 on 2–3, bus unpowered, 24 V limited to 100 mA on `VF` | The bus +12 V stays under 0.5 V |
| Field supply lost under a coil | Relay coil without a diode on OUT1, on; pull J1's + lead; scope `VF` | Never below -1.5 V |
| Wet output | `VF` linked to `OUT1+`, load from `OUT1-` to a J3 `GND` terminal | Load switches with A0 |

## 🔁 Firmware Regression (if present)

```bash
pio run -t test
```

## 📷 Test Setup

<!-- insert annotated image of bench setup under docs/assets/ and insert here -->

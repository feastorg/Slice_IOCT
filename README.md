# Industrial Digital I/O Controller (IOCT)

IOCT is a small PLC-style I/O module: four 12–24 V field inputs, each read
through an optocoupler with a switching threshold, and four photo-MOSFET relay
outputs (Omron G3VM-61VY4) that switch a load from the field supply or act as
dry contacts. It is for experiments that read sensors and drive valves,
contactors or lamps on a 24 V field supply. The bus E-stop turns every output
off in hardware.

**Board:** S, 70 × 100 mm, 2 layers · **MCU:** Arduino Nano ·
**Generation:** G3 · details in [`slice.yaml`](slice.yaml)

**Site:** [schematic, board renders, fab outputs and case](https://feastorg.github.io/hardware/Slice_IOCT/)

## Connections

All three terminal blocks sit on the front edge, bottom to top. Every position
of J2 and J3 is marked beside it: the channel number with `+` or `-`, `G` for
GND, or `VF`. J1 is marked `+24V` and `0V`. The legend along the top edge gives
the pin numbers. J2 and J3 take 24-20 AWG wire (0.2-0.5 mm²).

| Ref | Label on the board | What it carries |
| --- | --- | --- |
| J1 | `+24V`, `0V` | pin 1, the lower: +24 V field supply in; pin 2, the upper: 0 V of the field supply |
| J2 | J2 OUT | per output, three terminals: `OUTx-`, `OUTx+`, `VF` (pins 1–3 for OUT1, 4–6 OUT2, 7–9 OUT3, 10–12 OUT4) |
| J3 | J3 IN | per input, three terminals: `INx+`, `INx-`, `GND` (pins 1–3 for IN1, 4–6 IN2, 7–9 IN3, 10–12 IN4) |

J1 has a 30 V TVS diode; 30 V is the most it takes. **Fit a 3 A fuse in the
field supply's + lead, at the supply, and check the polarity. Connect its 0 V
first and remove it last,** with the supply off. A P-FET blocks
a reversed supply only if that supply floats. If its 0 V is also joined to the
Loaf's ground, swapped wires short it through this board's ground and the bus
ground pins, past the P-FET, and only a fuse at the supply sees that current.

J1 is a Phoenix 1990973, and its holes are 1.3 mm. Phoenix asks for 1.2 mm, but at JLC's
tolerance such a hole can come out at 1.12 mm. Phoenix's sheet gives no pin size. The 3D model
draws the pin 0.8 mm square, which is 1.13 mm across its corners.

**The four `VF` terminals are outputs. Never connect a supply to them.** A supply
on J1 is the only field supply this board takes.

**Low-voltage circuits only, never mains.** The field side has 0.50 mm to the
logic side: that is functional isolation, not safety isolation.

## Nano pin map

| Pin | Net | Purpose |
| --- | --- | --- |
| D2 | ESTOP_OK | E-stop input, buffered, LOW = stop |
| D3 | INT | bus INT (link JP4) |
| D4 | SYNC | bus SYNC (link JP5) |
| D5 | LED | WS2812B status LED |
| D6 | IN4 | input 4, HIGH = on |
| D7 | IN3 | input 3, HIGH = on |
| D8 | IN2 | input 2, HIGH = on |
| D9 | IN1 | input 1, HIGH = on |
| A0 | OUT1 | output 1, HIGH = on |
| A1 | OUT2 | output 2, HIGH = on |
| A2 | OUT3 | output 3, HIGH = on |
| A3 | OUT4 | output 4, HIGH = on |
| A4 / A5 | I2C_DAT / I2C_CLK | bus I2C (links JP3 / JP2) |

## Status

- Built: not yet built. The silkscreen title reads
  `BREAD Slice / I/O Controller / SLC_IOCT / G3 r1 12-2026`.
- Assembly: snap the JLC panel's rails off and sand the edge before soldering the
  hand parts; a break-off tab sits partly in front of D1. The hand parts are A1,
  D1, J1-J4, JP1 and U6-U9. JP1 also needs a 2.54 mm shunt: without one the `VF`
  terminals are dead.
- Tested: no bench records yet. The first power-up is in [Testing](docs/testing.md).
- Known issues: see the [open issues](https://github.com/feastorg/Slice_IOCT/issues).

## Use

The 5 V buck starts at about 7.6 V on the bus (8.1 V at most) and stops at about 6.7 V (7.4 V at
most), so it stays off while only USB feeds the Slice. D19 keeps USB off the 12 V: on USB alone
this Slice puts no more than the diode's leakage on the bus, under 0.5 V across 1 kΩ. Unplug USB
before you switch the Loaf off all the same: other Slices may lack this diode, and then put about
4 V there.

**If the 12 V fails while USB is in, the Nano goes on, and so do the outputs it holds on, as long as the
stop line is fed.** A load on J1's supply or on a dry contact then stays on. If the controller that feeds
the line goes off too, the outputs go off, and can come back by themselves with it. A load on `VF` from
the bus goes off, and comes on again by itself when the 12 V returns. Press the stop, or take USB out,
before you switch the 12 V on again.

Firmware: `firmware/` holds a sketch for the bench, not a product. It prints the
inputs once a second, and switches the outputs on single characters from the
serial monitor (`x`: all four off), for steps 9 to 14 of
[Testing](docs/testing.md). It has not run on hardware. It cannot see the 12 V or
the field supply: no pin of the Nano does. Any other sketch must read the e-stop
(D2 on a Nano) with no internal pull-up, as
[Slice firmware](https://github.com/feastorg/bread-infra/blob/main/spec/slice/firmware.md#e-stop-input)
requires of a G3 board.

### Inputs (J3)

- **Floating (isolated):** connect the sensor's output between `INx+` and
  `INx-`. The source must provide its own return path.
- **Board-referenced:** link `INx-` to the `GND` terminal beside it and drive
  `INx+` against board ground.

An input reads OFF below about 7 V and ON from 11 V; it is rated to 30 V. A
reversed input does no harm. An input draws about 12 mA at 24 V and 16 mA at
30 V. R19-R22 (3.9k, 5 %) take half of that, so that **a two-wire sensor reads
OFF**: its leakage of up to 1.5 mA makes at most 6.2 V across them. Use two-wire sensors on a
24 V supply, not 12 V, because they drop up to 8 V when on.

These figures are calculated, not measured. At 30 V, R3, R5, R7 and R9 take
0.18 W (0.30 W with the input reversed) and R19-R22 at most 0.24 W;
all are 0.5 W parts.

### Outputs (J2)

- **Wet contact:** link `VF` to `OUTx+` (the next terminal) and wire the load
  from `OUTx-` to a `GND` terminal on J3 (pins 3, 6, 9 and 12).
- **Dry contact:** leave `VF` unconnected and use `OUTx+` / `OUTx-` as a DC
  switch, up to 30 V.

**Either way round works,** wet or dry: with `VF` on `OUTx-` and the load on `OUTx+`,
or with the more positive wire of a dry contact on `OUTx-`, the output still
switches, and the E-stop still opens it. The relay and D13-D16 block in both
directions. This is from the data sheets, not measured.

**This is about the output's two terminals, not about the load.** A load with a
polarity, such as a valve with a built-in diode, still needs its positive end on the
more positive side. Turned round, its diode shorts the field supply as soon as the
output switches on. Only the fuse in the load's lead can then save the relay, and a
welded relay ignores the E-stop.

**The outputs have no short-circuit protection.** A short can weld a relay closed,
and then the E-stop no longer turns that load off. Fit a fuse of at most 0.7 A in
each load's lead, and do not make these outputs the only way to stop something
dangerous.

Each output is rated 0.7 A up to 50 °C at the relay, 0.53 A at 70 °C and 0.41 A at
85 °C (Omron K347, -8.3 mA/°C). **On the bus (JP1 on 2–3), the four outputs together may draw 1.2 A, not
4 x 0.7 A.** Keep filament lamps to 5 W at 24 V: a cold
filament draws about ten times its running current. Each output has a bidirectional TVS diode across it (33 V
standoff). Switch DC only: 24 V AC peaks at 34 V. **Fit a flyback diode across
an inductive load,** its band at the load's positive end: without it the TVS takes
the coil's energy at every switch-off.
If the field supply disappears while a coil is on, D18 carries the coil's current,
so that C8 is not reversed (-0.9 V in simulation, 0.7 A in 0.5 H).

Wet-contact load current returns through J3's `GND` terminals, the board's
ground pour and the NT2 net tie to J1 pin 2. Each J2/J3 position (Phoenix
1990106) is rated 2 A nominal, so one load per `GND` terminal (0.7 A) has
margin, and even the full 2 A VFIELD limit on one terminal stays within the
rating; spread the returns over the four terminals anyway.

The return copper is rated for the full 2 A on 1 oz, calculated and not
measured:

- **Heating:** the narrowest copper is 2.0 mm on B.Cu, from NT2 to J1 pin 2,
  a rise of about 2 °C at 2 A (IPC-2221). No via has to
  carry the full current: the `GND` pads of J3 and pin 2 of J1 join the copper on
  both layers, and the one via left on the J1 side takes about 0.5 A.
- **Voltage drop:** 11.5 mV from a J3 `GND` terminal to J1 pin 2 at 2 A. The
  board's ground sits about 10 mV above the field supply's 0 V, and less than
  1 mV separates the Nano's ground from the bus socket's side of NT1.
- **With JP1 on the bus +12 V,** the return goes through NT1 to J4 instead: 16
  mV at 2 A, so the Nano's ground sits up to 14 mV above the backplane's. Its
  narrowest copper is 1.5 mm, a rise of about 3 °C.
- **If the field supply's 0 V is also tied to the bus ground** somewhere else,
  the return splits between J1 and the backplane. Leave them separate to keep
  load current off the backplane.

These shifts do not reach the inputs, which read through optocouplers that
switch at 7 to 11 V, and are far below the 1.5 V low threshold of the 5 V I2C
bus.

### VFIELD (JP1)

JP1 picks where the `VF` terminals take their supply:

| JP1 shunt | VFIELD |
| --- | --- |
| 1–2 | the external supply on J1 |
| 2–3 | the bus +12 V |

VFIELD is limited to 2 A in total from J1 and to 1.2 A from the bus.

On 2–3 the bus feeds VFIELD through a resettable fuse and a Schottky diode:

- **F1** (PTTC SMD1812P200TF/16) trips on a short at a `VF` terminal, at about 3.5 A at room temperature and
  earlier when warm. D17 beside it warms it: I calculate that it trips at 2.3 to 2.5 A in 45 °C air, and still
  holds 1.2 A in 60 °C air. Remove the short and take the supply off for a minute to reset it.
- **D17** (PDS1040-13) keeps a supply that is wired to a `VF` terminal by mistake off the Loaf's +12 V. By
  calculation, in 45 °C air, it reaches 63 to 74 °C at 1.2 A, 82 to 103 °C at 2 A, and 109 to 135 °C in a short
  at 8 A that F1 takes its longest 2 s to break. It is rated to 150 °C.
- `VF` is then about 11.6 V at 0.7 A in simulation. Taking it from the bus loads the
  backplane's 12 V supply.

### E-stop

Bus E_STOP (J4 pin 6) reaches a 100k pull-down (R17) through R14 (1k), so an
open, low or unplugged line is a stop. U10 (74LVC1G17) buffers it to
ESTOP_OK, which drives Q2: Q2 closes the common return of all four output
relay LEDs, so a stop, or a Slice pulled from the bus, turns every output off
whatever the Nano does.
**When the stop is released, every output that the Nano still holds HIGH comes
back by itself.** A sketch must set A0 to A3 LOW on a stop and wait for a new
command. The Nano reads ESTOP_OK on D2 through R16 (1k). JP6
(BENCH, a solder jumper, open by default and marked OPEN IN LOAF) pulls the
line high through R18 (10k) for use off the Loaf; leave it open in a Loaf.

### Bus links (JP2–JP5)

JP2–JP5 are solder links, bridged by default, between the bus lines (I2C_CLK,
I2C_DAT, INT, SYNC) and the Nano. Cut one to isolate that line from the Nano.

More in the [documentation](https://feastorg.github.io/hardware/Slice_IOCT/),
including the
[r2 revision plan](https://feastorg.github.io/hardware/Slice_IOCT/revision-r2/).

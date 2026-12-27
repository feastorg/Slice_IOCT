---
title: "Testing Instructions"
description: "First power-up and first checks for the industrial digital I/O slice."
---

# Testing

The board is not built, so nothing has been measured. If a step fails, switch off, do what it says, and
repeat it before you go on. Values marked "calculated" are mine.

- **Sketch:** steps 1 to 8 need none. From step 9 on use the one in [`firmware/`](../firmware/). It has not
  run on a board yet. From the repo's root, `pio run -d firmware -t upload` builds it and loads it. Then
  `pio device monitor -d firmware` shows what it prints, at 115200 baud, and sends each character you type.
  Opening the monitor usually resets the Nano: all four outputs are then off.
  - Every second, and after each character, it prints one line. OUT1-4 are the pins A0 to A3:

    ```text
    D2=1 D6=0 D7=0 D8=0 D9=0 OUT1-4=1 0 0 0
    ```

    D9 is input 1, D6 is input 4. At the end it adds `STOP` in a stop. On the desk, with the Nano alone,
    D2 and D6 to D9 are open, so any values are right for them: only the line has to come. In the board, on
    USB alone and with nothing connected, it shows 0 everywhere, and `STOP`.
  - `1` to `4` switch output 1 to 4 on, and a second time does nothing. `x` switches all four off, at any
    time. It is the only character that switches off.
  - The LED is blue for the first second, then red while D2 is LOW, else green. Without the stop lead red is
    right.
  - A stop, however short, sets A0 to A3 LOW. They stay LOW until a new `1` to `4`: what you typed before the
    stop was over does not count.
  - It leaves D3 and D4 alone: they are INT and SYNC.
- **You need** a 5 V Nano, and two 1 × 15 sockets for it, soldered in its place; a 12 V bench supply and a
  **second bench supply** that can be set from 3 V to 24 V, both with a current limit and an output switch;
  a meter; an oscilloscope; a 2.54 mm shunt for JP1; short wires for J2, J3 and the Nano's socket; 220 Ω, 5
  W; 10 Ω, 50 W in a metal case, screwed to a metal plate; the **stop lead**, a wire with 1 kΩ and a switch
  in it; a thermometer (infrared, or a probe under insulating tape); and at the end a Loaf with its e-stop
  wired.
- **What can hurt:** nothing protects against reversed polarity on J4. The outputs have no short-circuit
  protection: the limit of the second supply does that job here. The resistors get hot enough to burn.
  **Never put mains on J1, J2 or J3.**
- **Releasing the stop can switch a load on.** The hardware does not remember a stop: every output that the
  Nano still asks for comes back at once. Only a sketch can hold it off. Keep clear of the load when you
  release the stop.
- **A supply that returns can switch a load on too.** No pin of the Nano sees the 12 V or the supply on J1.
  With USB in, an output that is on stays on without them, and its load comes on again by itself when they
  return. Send `x` before you switch either of them on again.
- **"Switch off"** means: the second supply, then USB out, then the 12 V. Wait until +5V and `VF` read under
  1 V. **The e-stop does not take the voltage off `VF`. Only the supply's switch does.**
- **If something smokes or gets hot: both supplies off at their output switches (in the Loaf, its supply
  too), then USB.**
- **Where to clip.** GND is J4 pins 1, 5 and 10, the `G` terminals of J3 and J1's `0V`: they are joined. The
  oscilloscope's ground is earthed and goes to GND only, never to an IN or OUT terminal.
- **The second supply must float** in steps 4 and 5. With it unplugged from the board, measure from its plus
  and its minus to the earth pin of its mains plug: both open. If a metal link joins minus to earth, take it
  off.

## Before power

1. **Look.** Lay the board on something that does not conduct, with the Nano out of its socket and no shunt
   on JP1. JP6, "OPEN IN LOAF", is open and stays open. U6 to U9: pin 1 at its mark. C8's black stripe is
   toward J1. D13 to D16 work either way round: the mark at one end means nothing. D1 shines out over the
   nearest board edge, its pin 1 at the end nearer the bus socket.
2. **Measure,** meter on ohms. A climbing reading can take a minute.

   | Red lead | Black lead | Good | If not |
   | --- | --- | --- | --- |
   | J4 pin 2 (12V) | GND | climbs above 10 kΩ | near 0: a short near J4 or F1. Under 10 kΩ, but not near 0: a short behind D19, see the next row |
   | D19 (back), the end with the band | GND | climbs above 10 kΩ | near 0: a short at C1 or U1 |
   | D19, meter on diode test: the end without the band | the end with the band | 0.1 to 0.4 V | swapped leads must not read the same: D19 is shorted or bridged |
   | +5V (Nano socket, 5V) | GND | climbs above 1 kΩ | near 0: a short near U1, L1 or D1 |
   | U1 pin 1 (back, at `*`), on the pin itself | +5V | under 1 Ω | solder it: without it +5V can rise far above 5 V |
   | J1 `+24V` | J1 `0V` | climbs above 10 kΩ | near 0: D4, C8, C9 or Q1 |
   | J2 `VF` | GND | above 10 kΩ | D18 is turned round and shorts the field supply |
   | J2, each `+`, meter on diode test, then again with the leads swapped | the `-` of the same number | open both ways | near 0: its TVS (D13 to D16) or its relay is shorted. 0.4 to 0.9 V one way: a one-way SMF33A |
   | J3, each `+` | the `-` of the same number | 3.7 to 4.1 kΩ | open: R19 to R22. Less: that input's zener |
   | J3, each `-` | GND | open | not isolated: look for solder at U2 to U5 |

## First power

Off the Loaf, J1 to J3 empty, Nano out, no shunt on JP1. 12 V supply: minus to J4 pin 1 ("GND"), plus to J4
pin 2 ("12V"), **limit 0.1 A**. Check the polarity at the wire ends with the meter first. Pin 3, beside the
plus, is the bus clock: 12 V must not touch it. Use the output switch, not a live plug.

3. Set 6 V and switch on: +5V stays near 0 V. Raise it slowly to 12 V: +5V comes at 7.1 to 8.1 V and reads
   4.9 to 5.1 V. The supply shows under 10 mA (calculated). Lower it: +5V goes at 6.1 to 7.4 V.
   - +5V above 5.3 V: the 12 V off at once, then check U1's pin 1. From 5.1 to 5.3 V: write it down and go
     on.
   - Supply at its limit: back to step 2. +5V missing or late: check D19, R23, R24, U1 and L1.

## Functions, without the Nano

Wires in the Nano's socket stand in for the sketch. Count the holes from the end away from "USB". J4's side:
D6 to D9 are the 9th to 12th (inputs 4, 3, 2, 1). J2's side: 5V is the 4th, A3 to A0 are the 9th to 12th
(outputs 4, 3, 2, 1). Put a wire in, or take it out, only when switched off.

4. **A reversed field supply.** Switch off and take the 12 V supply's wires off J4. Shunt on JP1 over "24V"
   and "VF". Second supply at 12 V, limit 20 mA, joined to nothing else: **plus to J1 `0V`, minus to
   `+24V`.** Switch on: it shows under 1 mA, and `VF` stays within 1 V of `0V`. Switch off, set the wires
   right, plus to `+24V`, and switch on: `VF` reads 12 V, or the first half proves nothing.
   - Current or voltage in the first half: Q1 or D3 is wrong. Do not go on. In both cases switch off, and
     take the wires off J1.
5. **Inputs.** 12 V supply back on J4 as in step 3, no wire on any `G`. Second supply, limit 30 mA: plus to
   J3 `1+`, minus to `1-`. Read the Nano's hole D9 to GND: under 0.5 V at 5 V, over 3 V at 11 V and above.
   The holes D8, D7 and D6 stay at 0 V. At 24 V the supply shows 11 to 13 mA (calculated).
   - Set 0 V, switch off, swap the two wires, and raise it again: the hole D9 stays at 0 V.
   - Then the same, without the swap, for `2+`/`2-` and the hole D8, `3+`/`3-` and D7, `4+`/`4-` and D6.
   - On at 5 V: that input's zener, the diodes D5 to D8. Never on: the diodes D9 to D12, or its optocoupler,
     U2 to U5.
   - Then switch off and take the wires off J3.
6. **The hardware stop, without firmware.** Second supply at 12 V, limit 0.3 A: minus to J1 `0V`, plus to
   `+24V`, shunt on "24V" and "VF". On J2 a wire from `VF` to `1+`, and the 220 Ω from `1-` to a `G` of J3.
   A wire in the socket from A0 to 5V: the output is asked to be on. The stop lead is not connected. Switch
   on. **The resistor stays at 0 V,** while J2 `1+` reads 12 V.
   - Switch off, and put the stop lead, closed, from the hole 5V to J4 pin 6 ("ESTOP"). Switch on: 11.5 to
     12.5 V on the resistor, about 0.05 A. Open the lead: 0 V at once. **Close it: the output comes back by
     itself.** With the lead closed, raise the second supply slowly to 24 V: 23 to 24.5 V on the resistor,
     0.10 to 0.12 A. Open the lead: 0 V. Then back to 12 V. The resistor takes 2.6 W and gets hot.
   - On without the stop lead: the stop does not work. Check U10, Q2 and JP6, and go no further. Never on:
     J4 pin 6 should read about 4.9 V, and A0 5 V. Then check U6 and R10.
7. **The other outputs.** Switch off, and move three things together: the wire from `VF`, the resistor and
   the wire at A0. `2+`, `2-` and A1, then `3+`, `3-` and A2, then `4+`, `4-` and A3. Each does the same as
   in step 6, with the lead closed and open. Last, the wire back to A0, the load still on output 4: 0 V.
   - The wrong output, or two together: look for a solder bridge at U6 to U9. In both cases switch off, and
     take the resistor, the wires on J1, J2 and in the socket, and the stop lead off.
8. **A field supply on `VF` by mistake.** Take the 12 V supply's wires off J4, and put the 1 kΩ of the stop
   lead, closed, from J4 pin 2 to pin 1: it carries D17's own leakage. Shunt on "VF" and "12V". Second
   supply at 12 V, limit 0.1 A: plus to a `VF`, minus to `G`. Switch on: `VF` reads 12 V, and J4 pin 2 stays
   under 0.5 V. More: D17 is wrong, and this board would feed a Loaf from the field. Do not use it.
   - In both cases switch off, and take the 1 kΩ and the wires off. No supply belongs on `VF` again. Take
     the shunt off too, and put the 12 V supply back on J4.

## USB and 12 V together

9. Put the Nano in, its USB socket over the word "USB", all wires out of the socket first. Load the sketch
   over USB, the 12 V off: +5V reads 4.3 to 5.0 V, and the LED is red, as the stop line is open. Less: USB
   out, back to step 2.
   - **USB must not reach the 12 V.** USB out. JP1 has no shunt, J1 to J3 are empty, the second supply is
     off. Take the 12 V supply's two wires off **at the supply**; their other ends stay in J4. Put the stop
     lead's 1 kΩ, closed, between the two free ends. USB in, at room temperature: under 0.5 V across the
     1 kΩ, while +5V still reads as before. About 4 V: D19 is shorted or bridged. In between: it is warm or
     leaks too much, so let it cool and measure again. Without the 1 kΩ its leakage alone can read more.
   - In both cases USB out, the stop lead off, and the two wires back on the supply, polarity checked. Step
     10 then shows that they still have contact in J4.
10. Limit 0.5 A. Oscilloscope on +5V, single shot, trigger at 5.3 V. Switch the 12 V on with USB in: the
    peak stays under 5.5 V, and +5V then reads 4.9 to 5.1 V. This once: normally the 12 V comes first.
    Switch the 12 V off, wait 10 s, and repeat with the trigger halfway between the two readings of +5V: it
    must fire, or the first result proves nothing. Take the oscilloscope off.
    - Above 5.5 V: check R23 and R24, and until then never have USB and 12 V on together.

## E-stop, with the sketch

From here on: 12 V on first, then USB, then the second supply.

11. J1 to J3 empty, no stop lead: it prints D2=0 and `STOP`, and the LED is red. Switch off, and put the
    stop lead, closed, from +5V to J4 pin 6, touching no other pin. Take +5V from the Nano's 6-pin ICSP
    header with a socket wire, not a clip: VCC, the pin that reads under 1 Ω to R18, the end nearer D1's
    edge, with everything off. Switch on: D2=1, no `STOP`, LED green. D6 to D9 are 0.
    - LED dark: check D1. D2 always 0: check R16.
12. Switch off, and set up output 1 with J1, the shunt and the 220 Ω as in step 6. Switch on: 0 V on the
    resistor. Send `1`: 11.5 to 12.5 V. Open the stop lead: 0 V, LED red. Close it: green, and **the
    resistor stays at 0 V** until the next `1`. If it comes back by itself, correct the sketch before you go
    on. Then `x`: 0 V again.
    - `1` again, then press the Nano's reset button: 0 V, and it stays there. If not: do not use the sketch.
13. **In the Loaf,** no other Slice in it. Switch off, and take the 12 V supply's wires and the stop lead
    off. J1 and the 220 Ω stay. JP6 is open. Seat the Slice with the Loaf off and its stop pressed. Loaf on,
    USB, second supply: LED red, 0 V on the resistor, also after `1`. Release: green, still 0 V. `1`: about
    12 V. Press: 0 V. Release: it stays at 0 V. Not red with the stop pressed: look at JP6.
    - Take USB out, then the Loaf off: 0 V. Loaf on: still 0 V. If not: do not use the sketch.
    - Then second supply off, Loaf off, take the Slice out and all wires off.

## At its limits

On the bench again, everything off.

14. **Four outputs at 0.7 A.** J1 empty, no shunt. **Turn the second supply's limit down to 0.7 A, and set 3
    V, before you connect it.** All in series: its plus to J2 `1+`, `1-` to `2+`, `2-` to `3+`, `3-` to
    `4+`, `4-` to its minus. The 12 V, USB and the stop lead as in step 11. All four off: 0 A. Then `x` and
    three of the four, `2` `3` `4`: 0 A. The missing one, `1`: 0.7 A. The same with `2`, with `3` and with
    `4` as the missing one. If the current flows with one missing, that output does not switch off: its relay
    or its TVS (D13 to D16) is shorted, or the TVS is a one-way SMF33A put in backwards. Each pair, `+` to
    `-`, reads 0.21 V or less at the start (0.3 Ω, Omron's limit). One reads far more: solder that relay
    again.
    - **The other way round.** Send `x`, second supply off, swap its two wires at `1+` and `4-`, on again.
      The four runs with one missing give the same, 0 A and then 0.7 A. If the current flows with one
      missing only this way round, its TVS is a one-way SMF33A: a load wired in reverse would run all the
      time. Change it.
    - 30 minutes, either way round. **Second supply off at 85 °C on U6 to U9,** my own limit. Send `x`
      before you switch it on again. Write the temperature down: over 50 °C at the relay, Omron allows less
      than 0.7 A.
    - Then switch off, let it cool, and take the wires off.
15. **`VF` from the bus at its limit.** 12 V supply: plus to J4 pins 2 **and** 9, minus to pins 1, 5 **and**
    10, limit 2 A, polarity checked again. Shunt on "VF" and "12V". The 10 Ω from `VF` to `G`. Switch on:
    1.1 to 1.2 A more than without it, about 13 W (calculated): do not touch the resistor. 30 minutes: D17
    and F1, on the back, stay under 85 °C, my own limit, and `VF` over 11 V. `VF` 0 V: check F1 and D17.
    Under 11 V, or too hot: use less than 1.2 A.
    - **If you have an electronic load,** it replaces the 10 Ω. Everything off, load at constant current and
      0 A, its plus to `VF`, its minus to `G`: that is GND, so it may be earthed. Switch on, then slowly to
      1.2 A, and back to 0 A before you switch off or after any stop. 25 W is enough. `VF` reads as with the
      resistor.
    - In both cases switch off, let it cool, and take the resistor or the load, and the shunt, off.

**A board that passes this page is still not ready for** mains, or for stopping anything dangerous by
itself: a shorted load can weld a relay on. Not tested: a short on `VF` (F1), 2 A from J1, a coil that loses
its supply (D18), filament lamps, INT, SYNC, I2C, the inputs held at 30 V, and a closed case.

## Results

| What (step first) | Expected | Read | Date |
| --- | --- | --- | --- |
| Board number, sketch, instruments | | | |
| 3: +5V comes, reads, goes | 7.1 to 8.1 V, 4.9 to 5.1 V, 6.1 to 7.4 V | | |
| 5: inputs 1 to 4 at 5 V / 11 V | under 0.5 V / over 3 V | | |
| 6 and 7: load on 1 to 4 at 12 V, stop open / closed | 0 V / 11.5 to 12.5 V | | |
| 8: J4 pin 2 with a supply on `VF` | under 0.5 V | | |
| 9: the 12 V supply's wires on USB alone, 1 kΩ | under 0.5 V | | |
| 10: peak on +5V | under 5.5 V | | |
| 14: highest drop / temperature at 0.7 A | 0.21 V / under 85 °C | | |
| 15: `VF` / D17 / F1 | over 11 V / under 85 °C | | |
| 4, 11, 12 and 13: as written | yes | | |

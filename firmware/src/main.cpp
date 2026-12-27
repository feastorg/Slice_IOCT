// Slice_IOCT: a sketch for the bench, for steps 9 to 14 of docs/testing.md.
//
// Serial, 115200 baud, single characters:
//   1, 2, 3, 4  output 1 to 4 on
//   x           all four off, at any time, and the only way off
// Every second, and after each of these, it prints the pins and the outputs 1 to 4, and
// STOP while that keeps them off:
//   D2=1 D6=0 D7=0 D8=0 D9=0 OUT1-4=1 0 0 0
#include <Arduino.h>
#include <avr/wdt.h>
#include <bread_slice_core.h>
#include <bsc_status_led.h>

static const uint8_t ESTOP_PIN = 2;
static const uint8_t IN_PINS[] = {6, 7, 8, 9}; // inputs 4, 3, 2, 1
static const uint8_t OUT_PINS[] = {A0, A1, A2, A3};
static const unsigned long PRINT_MS = 1000;
static const unsigned long RX_IDLE_MS = 100;

static bsc::EStop estop(ESTOP_PIN, bsc::EStop::NoPullUp);
static bsc::StatusLed statusLed;
static volatile bool stopEdge = false; // D2 has changed since the last pass

static void allOff()
{
    for (uint8_t pin : OUT_PINS)
        digitalWrite(pin, LOW);
}

// The hardware holds the outputs off only as long as the stop lasts, and that can be
// shorter than a pass. So both of its ends switch them off here, not in loop().
static void onStopChange()
{
    stopEdge = true;
    allOff();
}

// Not if a stop has come since the pass began. One that comes later is seen by
// onStopChange() as soon as interrupts are on again.
static void switchOn(uint8_t pin)
{
    noInterrupts();
    if (!stopEdge)
        digitalWrite(pin, HIGH);
    interrupts();
}

// At most 46 characters, so an empty transmit buffer takes it at once.
static void printState(bool stopped)
{
    Serial.print(F("D2="));
    Serial.print(digitalRead(ESTOP_PIN));
    for (uint8_t pin : IN_PINS)
    {
        Serial.print(F(" D"));
        Serial.print(pin);
        Serial.print('=');
        Serial.print(digitalRead(pin));
    }
    Serial.print(F(" OUT1-4="));
    for (uint8_t i = 0; i < 4; i++)
    {
        if (i)
            Serial.print(' ');
        Serial.print(digitalRead(OUT_PINS[i]));
    }
    if (stopped)
        Serial.print(F(" STOP"));
    Serial.println();
}

void setup()
{
    // The flag of a watchdog reset keeps the watchdog on, at 16 ms, whatever
    // wdt_disable() does. Without a bootloader nothing else clears it.
    MCUSR = 0;
    wdt_disable();
    allOff(); // the level before the pin is an output
    for (uint8_t pin : OUT_PINS)
        pinMode(pin, OUTPUT);
    for (uint8_t pin : IN_PINS)
        pinMode(pin, INPUT);
    estop.begin();
    statusLed.begin();
    statusLed.set(bsc::StatusLed::Boot);
    Serial.begin(115200);
    bsc::bootWait(estop, 1000, nullptr); // nothing is on yet
    attachInterrupt(digitalPinToInterrupt(ESTOP_PIN), onStopChange, CHANGE);
    wdt_enable(WDTO_1S);
}

void loop()
{
    wdt_reset();
    const unsigned long now = millis();

    noInterrupts();
    const bool edge = stopEdge;
    stopEdge = false;
    interrupts();
    estop.update(edge || digitalRead(ESTOP_PIN) == LOW, now);
    const bool stopped = estop.asserted();
    if (stopped)
        allOff();
    statusLed.set(bsc::StatusLed::stateFor(stopped, false));

    static unsigned long lastPrint = 0, lastRx = 0;
    static bool wasStopped = true; // so that nothing sent before the start counts
    static bool flood = false;
    int n = Serial.available();
    // A full buffer may have lost an x.
    if (n >= SERIAL_RX_BUFFER_SIZE - 1)
    {
        allOff();
        flood = true;
    }
    if (n)
        lastRx = now;
    else if (now - lastRx >= RX_IDLE_MS)
        flood = false;
    // What came before the end of a stop or of a flood switches nothing on, whether it has
    // been read or not. All four are off in that time, so an x may be dropped too.
    if (stopped || wasStopped || flood)
    {
        while (n--)
            Serial.read();
    }
    else if (n)
    {
        const char c = Serial.read(); // one a pass
        if (c >= '1' && c <= '4')
            switchOn(OUT_PINS[c - '1']);
        else if (c == 'x')
            allOff();
        if (c != '\r' && c != '\n')
            lastPrint = now - PRINT_MS;
    }
    wasStopped = stopped;

    // Only into an empty transmit buffer, so printing never waits.
    if (now - lastPrint >= PRINT_MS && Serial.availableForWrite() >= SERIAL_TX_BUFFER_SIZE - 1)
    {
        lastPrint = now;
        printState(stopped);
    }
}

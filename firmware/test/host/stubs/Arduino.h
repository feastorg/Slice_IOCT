// Host stand-in for the Arduino core: the calls the firmware makes, no more.
// A test sets the pins and the clock and reads what the firmware printed.
#pragma once
#include <stdint.h>
#include <string>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define CHANGE 1
enum { A0 = 14, A1, A2, A3 };

// millis() returns hostMs and then adds hostMsStep, so a wait loop can end.
inline unsigned long hostMs = 0;
inline unsigned long hostMsStep = 0;
inline int hostLevel[22]; // what digitalRead sees, and the last digitalWrite
// The last pinMode, -1 before the first.
inline int hostMode[22] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                           -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
inline void (*hostBeforePin)(uint8_t pin, int level) = nullptr; // before a digitalWrite
inline void (*hostOnPin)(uint8_t pin) = nullptr;                // after a digitalWrite or pinMode
inline void (*hostOnRead)() = nullptr;                          // before a digitalRead

inline unsigned long millis() { const unsigned long t = hostMs; hostMs += hostMsStep; return t; }

inline void (*hostIsr)() = nullptr;
inline int hostIsrPin = -1, hostIsrMode = -1;
inline bool hostMasked = false, hostIsrPending = false;
// A change of the pin that has the interrupt.
inline void hostEdge()
{
    if (hostMasked)
        hostIsrPending = true;
    else if (hostIsr)
        hostIsr();
}
inline void noInterrupts() { hostMasked = true; }
inline void interrupts()
{
    hostMasked = false;
    if (hostIsrPending)
    {
        hostIsrPending = false;
        hostEdge();
    }
}
#define digitalPinToInterrupt(pin) (pin)
inline void attachInterrupt(uint8_t pin, void (*isr)(), int mode)
{
    hostIsrPin = pin;
    hostIsrMode = mode;
    hostIsr = isr;
}

inline void pinMode(uint8_t pin, uint8_t mode)
{
    hostMode[pin] = mode;
    if (hostOnPin)
        hostOnPin(pin);
}
inline int digitalRead(uint8_t pin)
{
    if (hostOnRead)
        hostOnRead();
    return hostLevel[pin];
}
inline void digitalWrite(uint8_t pin, uint8_t v)
{
    if (hostBeforePin)
        hostBeforePin(pin, v);
    hostLevel[pin] = v;
    if (hostOnPin)
        hostOnPin(pin);
}

#define F(s) (s)
#define SERIAL_TX_BUFFER_SIZE 64
#define SERIAL_RX_BUFFER_SIZE 64 // holds 63 bytes; `in` is not limited
// Bytes a test puts in `in` are what the firmware reads; `out` is what it printed.
class HardwareSerial
{
public:
    std::string in, out;
    unsigned long baud = 0;
    int room = SERIAL_TX_BUFFER_SIZE - 1; // of the transmit buffer
    void begin(unsigned long b) { baud = b; }
    int available() { return (int)in.size(); }
    int availableForWrite() { return room; }
    int read()
    {
        if (in.empty())
            return -1;
        const int c = (unsigned char)in[0];
        in.erase(0, 1);
        return c;
    }
    void print(const char *s) { out += s; }
    void print(char c) { out += c; }
    void print(int v) { out += std::to_string(v); }
    void println() { out += "\r\n"; }
};
inline HardwareSerial Serial;

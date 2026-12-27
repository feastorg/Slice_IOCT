// The bench sketch against a model of the board: Q2 lets an output conduct only while its
// pin is HIGH and there is no stop.
#include <Arduino.h>
#include <string.h>
#include "check.h"
#include "../../src/main.cpp"

static const int STOP = 2;
static const int OUT[4] = {A0, A1, A2, A3};

static bool on(int i) { return hostMode[OUT[i]] == OUTPUT && hostLevel[OUT[i]] == HIGH && hostLevel[STOP] == HIGH; }
static bool pinsAre(const char *levels)
{
    for (int i = 0; i < 4; i++)
        if (hostLevel[OUT[i]] != levels[i] - '0')
            return false;
    return true;
}
static bool sawOn; // an output conducted
static void onPin(uint8_t)
{
    for (int i = 0; i < 4; i++)
        sawOn |= on(i);
}
static void run(int ms)
{
    while (ms--)
    {
        hostMs++;
        loop();
    }
}
static void send(const char *s)
{
    Serial.in += s;
    run((int)strlen(s));
}
static bool staysOff(int ms) // nothing comes on by itself
{
    sawOn = false;
    onPin(0);
    run(ms);
    return !sawOn && pinsAre("0000");
}
static bool printed(const char *s) { return Serial.out.find(s) != std::string::npos; }
static void press() { hostLevel[STOP] = LOW; hostEdge(); }
static void release() { hostLevel[STOP] = HIGH; hostEdge(); }
static void blip() // a stop that is over before the sketch can look
{
    press();
    release();
}
static void allOn()
{
    send("1234");
    CHECK(pinsAre("1111"));
}
static bool led(int r, int g, int b)
{
    const uint8_t *f = bsc_host_led_frame; // green, red, blue
    return f[0] == g && f[1] == r && f[2] == b;
}
static bool ledBlue() { return led(0, 0, 50); }
static bool ledRed() { return led(50, 0, 0); }
static bool ledGreen() { return led(0, 25, 0); }

static void start()
{
    hostMsStep = 1;
    setup();
    hostMsStep = 0;
}

static bool stray; // another pin was written: that would switch its pull-up on
static void beforePin(uint8_t pin, int) { stray |= pin < A0 || pin > A3; }

int main()
{
    hostBeforePin = beforePin;
    // The start: each output LOW before it is one, plain inputs, blue all through the wait.
    hostOnPin = onPin;
    hostLevel[STOP] = HIGH;
    for (int pin : OUT)
        hostLevel[pin] = HIGH; // they float
    Serial.in = "1234";
    static bool blue = true;
    static int reads = 0;
    hostOnRead = [] {
        blue &= ledBlue();
        reads++;
    };
    start();
    hostOnRead = nullptr;
    CHECK(blue && reads > 100 && ledBlue() && hostMs >= 1000);
    CHECK(!sawOn && pinsAre("0000"));
    for (int pin : OUT)
        CHECK(hostMode[pin] == OUTPUT);
    for (int pin = 0; pin < 14; pin++) // D5 is set in the LED's own header; D3 and D4 stay alone
        CHECK(hostMode[pin] == (pin == 2 || (pin >= 6 && pin <= 9) ? INPUT : -1));
    CHECK(hostIsrPin == STOP && hostIsrMode == CHANGE);
    CHECK(Serial.baud == 115200);
    CHECK(hostWdtWentOff && hostWdtOn);
    // Nothing comes on by itself, nor from what was sent before the start.
    CHECK(staysOff(5000) && ledGreen());
    CHECK(hostWdtResets == 5000);

    // One line a second, each pin under its own name.
    for (int pin = 6; pin <= 9; pin++)
    {
        hostLevel[pin] = HIGH;
        Serial.out.clear();
        run(1000);
        std::string want = "D2=1 D6=0 D7=0 D8=0 D9=0 OUT1-4=0 0 0 0\r\n";
        want[want.find("D" + std::to_string(pin)) + 3] = '1';
        CHECK(Serial.out == want);
        hostLevel[pin] = LOW;
    }
    Serial.out.clear();
    run(5000);
    CHECK(Serial.out.size() == 5 * strlen("D2=1 D6=0 D7=0 D8=0 D9=0 OUT1-4=0 0 0 0\r\n"));

    // Each character on its own output, with no toggle; and the line at once.
    const char *const after[4] = {"1000", "0100", "0010", "0001"};
    for (int i = 0; i < 4; i++)
    {
        const char c[2] = {(char)('1' + i), 0};
        for (int again = 0; again < 3; again++)
        {
            send(c);
            CHECK(pinsAre(after[i]));
        }
        send("x");
        CHECK(pinsAre("0000"));
    }
    Serial.out.clear();
    send("1");
    CHECK(Serial.out == "D2=1 D6=0 D7=0 D8=0 D9=0 OUT1-4=1 0 0 0\r\n"); // the page's example
    send("3");
    CHECK(printed(" OUT1-4=1 0 1 0\r\n"));
    run(100000);
    CHECK(pinsAre("1010"));
    // Line ends and other characters do nothing.
    send("\r\n");
    send("0X5/ ab\xff");
    CHECK(pinsAre("1010") && !stray);
    // x behind what is still unread: off in the end.
    Serial.in = "1234x";
    run(5);
    CHECK(pinsAre("0000") && staysOff(100));

    // A stop: off at once, before any pass; red; and off for good after it.
    for (int ms : {0, 1, 5, 24, 100, 3000})
    {
        allOn();
        press();
        CHECK(pinsAre("0000"));
        run(ms);
        CHECK(ms == 0 || ledRed());
        release();
        run(1);
        CHECK(ledRed()); // also when only the interrupt has seen it
        CHECK(staysOff(5000) && ledGreen());
    }
    // At its end the interrupt switches off again.
    allOn();
    hostLevel[STOP] = LOW;
    release();
    CHECK(pinsAre("0000"));
    run(100);
    // The main loop does so too, without the interrupt.
    allOn();
    hostLevel[STOP] = LOW;
    run(1);
    CHECK(pinsAre("0000"));
    hostLevel[STOP] = HIGH;
    CHECK(staysOff(1000));
    // A character that waits as the stop comes.
    Serial.in = "1";
    press();
    run(1);
    CHECK(pinsAre("0000"));
    release();
    CHECK(staysOff(1000));
    // Green only when the line has been HIGH for 25 ms, and a new character then counts.
    press();
    run(10);
    release();
    run(25);
    CHECK(ledRed());
    run(2);
    CHECK(ledGreen());
    send("2");
    CHECK(pinsAre("0100"));
    Serial.out.clear();
    press();
    run(1100);
    CHECK(Serial.out == "D2=0 D6=0 D7=0 D8=0 D9=0 OUT1-4=0 0 0 0 STOP\r\n");
    release();
    run(100);

    // A stop just before the pin is set, or while it is set, in a command.
    static bool armed;
    for (int before = 0; before < 2; before++)
        for (const char *c : {"1", "2", "3", "4"})
        {
            armed = true;
            static bool isBefore;
            isBefore = before;
            hostBeforePin = [](uint8_t, int level) {
                if (armed && level == HIGH && isBefore)
                {
                    armed = false;
                    blip();
                }
            };
            hostOnPin = [](uint8_t pin) {
                if (armed && hostLevel[pin] == HIGH)
                {
                    armed = false;
                    blip();
                }
            };
            send(c);
            hostBeforePin = beforePin;
            hostOnPin = onPin;
            CHECK(!armed && staysOff(1000));
        }
    // One that comes and goes as the pass has just looked at the line, or prints: from then
    // on nothing is on, not even for a pass.
    static int readsLeft;
    for (int at = 1; at <= 3; at++)
    {
        allOn();
        readsLeft = at;
        hostOnRead = [] {
            if (--readsLeft == 0)
            {
                hostOnRead = nullptr;
                blip();
                sawOn = false;
            }
        };
        send("1");
        CHECK(readsLeft == 0 && !sawOn && staysOff(2000));
    }

    // What was sent before the end of a stop switches nothing on, read or still unread.
    for (const char *old : {"1", "2", "3", "4", "1234"})
        for (int unread = 0; unread < 2; unread++)
        {
            press();
            run(100);
            if (!unread)
                send(old);
            release();
            do // the last of these passes is the first after the end
            {
                if (unread)
                    Serial.in = old;
                run(1);
            } while (estop.asserted());
            CHECK(Serial.in.empty() && staysOff(200));
            send("1");
            CHECK(pinsAre("1000")); // a new one counts
            send("x");
        }

    // A full receive buffer: off, and nothing on until it has been quiet for 100 ms.
    allOn();
    Serial.in = std::string(62, 'b');
    run(1);
    CHECK(pinsAre("1111"));
    Serial.in = std::string(59, 'b') + "1234";
    run(1);
    CHECK(pinsAre("0000") && Serial.in.empty());
    for (int i = 0; i < 10; i++)
    {
        Serial.in = "1234";
        run(99);
    }
    CHECK(pinsAre("0000"));
    run(2);
    send("4");
    CHECK(pinsAre("0001"));

    // Printing never waits, nor holds anything up.
    run(100);
    Serial.room = SERIAL_TX_BUFFER_SIZE - 2;
    Serial.out.clear();
    run(3000);
    CHECK(Serial.out.empty());
    press();
    run(1);
    CHECK(pinsAre("0000") && ledRed());
    Serial.room = SERIAL_TX_BUFFER_SIZE - 1;
    run(1);
    CHECK(printed("STOP\r\n") && Serial.out.size() < SERIAL_TX_BUFFER_SIZE);

    // The stop held at power-up: red with the first pass, nothing on, also after the release.
    start();
    run(1);
    CHECK(ledRed());
    send("1234");
    release();
    CHECK(staysOff(3000) && ledGreen());
    return checkReport("test_sketch");
}

#if defined(PIO_UNIT_TESTING)

#elif defined(ARDUINO)
#include <Arduino.h>
#include <math.h>
#include <max2871.h>
#include "command_interface.h"

// Requests arrive in megahertz. The driver takes integer kilohertz.
static uint32_t mhzToKHz(double mhz)
{
    return static_cast<uint32_t>(lround(mhz * 1000.0));
}

// Project 3 signal-generator board wiring.
static constexpr double  REF_MHZ     = 60.0;
static constexpr double  STARTUP_RF_MHZ = 35.113;

class BitBangMAX2871Transport : public I_MAX2871Transport, public IDelayProvider {
public:
    explicit BitBangMAX2871Transport(uint8_t clockPin, uint8_t dataPin, uint8_t lePin, uint8_t lockPin = 0xFF)
        : _clockPin(clockPin), _dataPin(dataPin), _lePin(lePin), _lockPin(lockPin) {}

    void begin()
    {
        pinMode(_clockPin, OUTPUT);
        pinMode(_dataPin, OUTPUT);
        pinMode(_lePin, OUTPUT);
        digitalWrite(_clockPin, LOW);
        digitalWrite(_dataPin, LOW);
        digitalWrite(_lePin, LOW);
        if (_lockPin != 0xFF) {
            pinMode(_lockPin, INPUT);
        }
    }

    void delayMs(uint32_t ms) override
    {
        ::delay(ms);
    }

    void spiWriteRegister(uint32_t value) override
    {
        digitalWrite(_lePin, LOW);
        shiftOut(_dataPin, _clockPin, MSBFIRST, static_cast<uint8_t>(value >> 24));
        shiftOut(_dataPin, _clockPin, MSBFIRST, static_cast<uint8_t>(value >> 16));
        shiftOut(_dataPin, _clockPin, MSBFIRST, static_cast<uint8_t>(value >> 8));
        shiftOut(_dataPin, _clockPin, MSBFIRST, static_cast<uint8_t>(value));
        delayMicroseconds(10);
        digitalWrite(_lePin, HIGH);
        delayMicroseconds(10);
        digitalWrite(_lePin, LOW);
    }

    bool readMuxout() override
    {
        if (_lockPin == 0xFF) {
            return false;
        }
        return digitalRead(_lockPin) == HIGH;
    }

private:
    uint8_t _clockPin;
    uint8_t _dataPin;
    uint8_t _lePin;
    uint8_t _lockPin;
};

BitBangMAX2871Transport lo1Transport(PIN_CLK_LO1, PIN_DAT_LO1, PIN_LE_LO1, PIN_LOCK_DET1);

MAX2871 lo1(mhzToKHz(REF_MHZ), lo1Transport, lo1Transport);

double currentRfInputMhz = STARTUP_RF_MHZ;

static void printFrequencyPlan()
{
    Serial.println(F("\nSignal Generator"));
    Serial.print(F("Ref clk: ")); Serial.print(REF_MHZ, 3); Serial.println(F(" MHz"));
    Serial.print(F("LO1    : ")); Serial.print(lo1.fmn2freq() / 1000.0, 3); Serial.println(F(" MHz"));
}

static void printLoSummary(const __FlashStringHelper* label, const MAX2871& lo)
{
    Serial.print(label);
    Serial.print(F(" M=")); Serial.print(lo.M);
    Serial.print(F(" F=")); Serial.print(lo.Frac);
    Serial.print(F(" N=")); Serial.print(lo.N);
    Serial.print(F(" DIVA=")); Serial.println(1 << lo.DIVA);
}

void printStatus()
{
    printFrequencyPlan();
    printLoSummary(F("LO1"), lo1);
    for (uint8_t reg = 0; reg <= 5; ++reg) {
        Serial.print(F("R"));
        Serial.print(reg);
        Serial.print(F(": 0x"));
        Serial.println(lo1.Curr.Reg[reg], HEX);
    }
}

void tuneTo(double mhz)
{
    lo1.setFrequency(mhzToKHz(mhz));
    currentRfInputMhz = lo1.fmn2freq() / 1000.0;
}

void setup()
{
    Serial.begin(115200);
    const uint32_t serialStart = millis();
    while (!Serial && (millis() - serialStart) < 2000U) {
        // Wait briefly for USB serial on boards that need it.
    }

    lo1Transport.begin();

    // D5 is RF enable on this older board.
    pinMode(PIN_RF_EN1, OUTPUT);

    // Enable the board's RF output path.
    digitalWrite(PIN_RF_EN1, HIGH);

    lo1.begin();
    lo1.outputSelect(RF_ALL);
    lo1.outputPower(+5, RF_ALL);

    tuneTo(currentRfInputMhz);
    printBanner();
    printStatus();
}

void loop()
{
    pollSerial();
}

#else
int main()
{
    return 0;
}
#endif

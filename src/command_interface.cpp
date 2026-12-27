#include "command_interface.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

namespace {

char inputBuffer[INPUT_BUFFER_SIZE];
size_t inputLength = 0;

bool equalsIgnoreCaseWord(const char* lhs, size_t length, const char* rhs)
{
    size_t index = 0U;
    while (index < length && rhs[index] != '\0') {
        const char lc = static_cast<char>(tolower(lhs[index]));
        const char rc = static_cast<char>(tolower(rhs[index]));
        if (lc != rc) {
            return false;
        }
        ++index;
    }
    return (index == length) && (rhs[index] == '\0');
}

void trimWhitespace(char* text)
{
    if (text == nullptr) {
        return;
    }
    char* start = text;
    while (*start != '\0' && isspace(static_cast<unsigned char>(*start)) != 0) {
        ++start;
    }
    if (start != text) {
        memmove(text, start, strlen(start) + 1U);
    }
    size_t len = strlen(text);
    while (len > 0U && isspace(static_cast<unsigned char>(text[len - 1U])) != 0) {
        text[len - 1U] = '\0';
        --len;
    }
}

void handleCommand(char* line);

} // namespace

void tuneTo(double mhz);
void printStatus();

void printBanner()
{
    Serial.println();
    Serial.println(F("=== Signal Generator Console ==="));
    Serial.println(F("Commands:"));
    Serial.println(F("  <MHz>                 Program LO1 frequency directly"));
    Serial.println(F("  help                  Show this list"));
    Serial.println(F("  status                Report LO1 plan"));
    Serial.println(F("  info                  Show board pin assignments"));
    Serial.println();
}

// cppcheck-suppress unusedFunction
void pollSerial()
{
    while (Serial.available() > 0) {
        const char incoming = static_cast<char>(Serial.read());
        if (incoming == '\r') {
            continue;
        }
        if (incoming == '\n') {
            inputBuffer[inputLength] = '\0';
            handleCommand(inputBuffer);
            inputLength = 0;
        } else if (inputLength < (INPUT_BUFFER_SIZE - 1U)) {
            inputBuffer[inputLength++] = incoming;
        } else {
            inputLength = 0;
            Serial.println(F("Input too long, line cleared."));
        }
    }
}
namespace {
void handleCommand(char* line)
{
    if (line == nullptr) {
        return;
    }
    trimWhitespace(line);
    if (line[0] == '\0') {
        return;
    }

    char* endPointer = nullptr;
    const double mhz = strtod(line, &endPointer);
    if ((endPointer != nullptr) && (endPointer != line) && (*endPointer == '\0')) {
        if (mhz < MIN_RF_INPUT_MHZ || mhz > MAX_RF_INPUT_MHZ) {
            Serial.println(F("Frequency out of range (23.5 to 6000 MHz)."));
            return;
        }
        tuneTo(mhz);
        printStatus();
        return;
    }

    const char* commandEnd = line;
    while (*commandEnd != '\0' && isspace(static_cast<unsigned char>(*commandEnd)) == 0) {
        ++commandEnd;
    }
    const size_t commandLength = static_cast<size_t>(commandEnd - line);

    if (equalsIgnoreCaseWord(line, commandLength, "help")) {
        printBanner();
        return;
    }
    if (equalsIgnoreCaseWord(line, commandLength, "status")) {
        printStatus();
        return;
    }
    if (equalsIgnoreCaseWord(line, commandLength, "info")) {
        Serial.println(F("Pin assignments (Project 3 board):"));
        Serial.print(F("  LO1 CLK     -> A"));
        Serial.println(PIN_CLK_LO1 - A0);
        Serial.print(F("  LO1 DATA    -> A"));
        Serial.println(PIN_DAT_LO1 - A0);
        Serial.print(F("  LO1 LE      -> A"));
        Serial.println(PIN_LE_LO1 - A0);
        Serial.print(F("  RF_EN1      -> D"));
        Serial.println(PIN_RF_EN1);
        Serial.print(F("  LOCK_DET    -> D"));
        Serial.println(PIN_LOCK_DET1);
        return;
    }

    Serial.print(F("Unknown command: "));
    Serial.write(reinterpret_cast<const uint8_t*>(line), commandLength);
    Serial.println();
    Serial.println(F("Type 'help' for a list of commands."));
}

} // namespace

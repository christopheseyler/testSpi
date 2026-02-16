#pragma once

#include "ConsoleStream.h"

class ConsoleArduino : public ConsoleStream
{
public:
    ConsoleArduino() = default;
    ~ConsoleArduino() = default;


    void begin(uint32_t baudrate)
    {
        Serial.begin(baudrate);
    }


    bool available() override
    {
        return Serial.available();
    }

    char read() override
    {
        return Serial.read();
    }

    void write(char c) override
    {
        Serial.write(c);
    }

    void write(const char* str) override
    {
        Serial.print(str);
    }
};
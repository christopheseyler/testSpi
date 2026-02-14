#pragma once

class Console
{
public:
    Console() = default;
    virtual ~Console() = default;

    virtual bool available() = 0;
    virtual char read() = 0;
    virtual void write(char c) = 0;
    virtual void write(const char* str)
    {
        while (*str)
        {
            write(*str++);
        }
    }
};
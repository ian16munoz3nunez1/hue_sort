#include "led.h"

Led::Led(int pin)
{
    this->pin = pin;
    pinMode(this->pin, OUTPUT);
}

void Led::on()
{
    digitalWrite(pin, HIGH);
}

void Led::off()
{
    digitalWrite(pin, LOW);
}

void Led::blink(int n, int t)
{
    for(int i = 0; i < n; i++)
    {
        digitalWrite(pin, HIGH);
        delay(t);
        digitalWrite(pin, LOW);
        delay(t);
    }
}

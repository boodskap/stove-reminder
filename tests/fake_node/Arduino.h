// Just enough of Arduino to run the sketch on a computer. Time passes only in delay(). D6 and D7
// lead to a pretend AMG8833 that follows the I2C signals bit by bit, and D0 to a buzzer and a button.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
void delay(uint32_t ms);
inline void delayMicroseconds(uint32_t) {}
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t level);
int digitalRead(uint8_t pin);

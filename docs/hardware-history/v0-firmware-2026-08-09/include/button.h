#pragma once

#include <Arduino.h>

enum class ButtonEvent {
    None,
    ShortPress,
    LongPress,
};

class Button {
public:
    explicit Button(uint8_t pin);

    void begin();
    ButtonEvent update();
    bool isPressed() const;

private:
    uint8_t _pin;
    bool _lastRawPressed = false;
    bool _stablePressed = false;
    uint32_t _lastRawChangeMs = 0;
    uint32_t _pressStartedMs = 0;
};

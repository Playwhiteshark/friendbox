#include "button.h"
#include "config.h"

Button::Button(uint8_t pin) : _pin(pin) {}

void Button::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _lastRawPressed = (digitalRead(_pin) == LOW);
    _stablePressed = _lastRawPressed;
    _lastRawChangeMs = millis();
    if (_stablePressed) {
        _pressStartedMs = millis();
    }
}

bool Button::isPressed() const {
    return digitalRead(_pin) == LOW;
}

ButtonEvent Button::update() {
    const uint32_t now = millis();
    const bool rawPressed = (digitalRead(_pin) == LOW);

    if (rawPressed != _lastRawPressed) {
        _lastRawPressed = rawPressed;
        _lastRawChangeMs = now;
    }

    if ((now - _lastRawChangeMs) < FriendBoxConfig::BUTTON_DEBOUNCE_MS) {
        return ButtonEvent::None;
    }

    if (rawPressed == _stablePressed) {
        return ButtonEvent::None;
    }

    _stablePressed = rawPressed;

    if (_stablePressed) {
        _pressStartedMs = now;
        return ButtonEvent::None;
    }

    const uint32_t heldMs = now - _pressStartedMs;
    return heldMs >= FriendBoxConfig::BUTTON_LONG_PRESS_MS
               ? ButtonEvent::LongPress
               : ButtonEvent::ShortPress;
}

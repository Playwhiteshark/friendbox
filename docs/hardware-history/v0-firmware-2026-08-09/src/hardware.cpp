#include "hardware.h"
#include "config.h"

void Hardware::begin() {
    pinMode(FriendBoxConfig::PIN_DISPLAY_POWER, OUTPUT);
    digitalWrite(FriendBoxConfig::PIN_DISPLAY_POWER, HIGH);

    pinMode(FriendBoxConfig::PIN_BACKLIGHT, OUTPUT);
    digitalWrite(FriendBoxConfig::PIN_BACKLIGHT, HIGH);

    if (FriendBoxConfig::USE_STATUS_LED) {
        pinMode(FriendBoxConfig::PIN_STATUS_LED, OUTPUT);
        digitalWrite(FriendBoxConfig::PIN_STATUS_LED, LOW);
    }
}

void Hardware::setConnected(bool connected) {
    _connected = connected;
}

void Hardware::flashLed(uint32_t durationMs) {
    if (!FriendBoxConfig::USE_STATUS_LED) {
        return;
    }
    _flashUntilMs = millis() + durationMs;
}

void Hardware::update() {
    if (!FriendBoxConfig::USE_STATUS_LED) {
        return;
    }

    const bool flashing = static_cast<int32_t>(_flashUntilMs - millis()) > 0;

    // Connected: LED normally on, flash by briefly turning it off.
    // Disconnected: LED normally off, flash by briefly turning it on.
    const bool ledOn = flashing ? !_connected : _connected;
    digitalWrite(FriendBoxConfig::PIN_STATUS_LED, ledOn ? HIGH : LOW);
}

#pragma once

#include <Arduino.h>

class Hardware {
public:
    void begin();
    void update();

    void setConnected(bool connected);
    void flashLed(uint32_t durationMs = 180);

private:
    bool _connected = false;
    uint32_t _flashUntilMs = 0;
};

#pragma once

#include <Arduino.h>

class FriendBoxDisplay {
public:
    void begin();

    void showBoot(const char *deviceId);
    void showWifiSetup(const char *apName, const char *password);
    void showHome(const char *deviceId,
                  const char *selectedMessage,
                  size_t selectedIndex,
                  size_t messageCount,
                  bool wifiConnected,
                  bool mqttConnected);
    void showIncoming(const String &message);
    void showSent(const char *message);
    void showNotice(const char *title, const char *line1, const char *line2 = nullptr);

private:
    void drawCentered(const String &text, int16_t y, uint8_t size, uint16_t color);
    void drawStatusDot(int16_t x, int16_t y, bool on);
};

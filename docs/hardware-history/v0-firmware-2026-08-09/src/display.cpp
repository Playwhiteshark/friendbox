#include "display.h"

#include <Arduino_GFX_Library.h>

#include "config.h"

namespace {
Arduino_DataBus *bus = nullptr;
Arduino_GFX *gfx = nullptr;

constexpr uint16_t COLOR_BG = BLACK;
constexpr uint16_t COLOR_TEXT = WHITE;
constexpr uint16_t COLOR_MUTED = 0x8410;  // medium grey
constexpr uint16_t COLOR_ACCENT = CYAN;
constexpr uint16_t COLOR_OK = GREEN;
constexpr uint16_t COLOR_BAD = RED;
constexpr uint16_t COLOR_WARM = YELLOW;
} // namespace

void FriendBoxDisplay::begin() {
    // Pin/bus definition mirrors LILYGO's official Arduino_GFXDemo for T-Display-S3.
    bus = new Arduino_ESP32PAR8Q(
        7, 6, 8, 9,
        39, 40, 41, 42, 45, 46, 47, 48);

    gfx = new Arduino_ST7789(
        bus,
        5,   // RST
        0,   // constructor rotation; setRotation below is authoritative
        true,
        170,
        320,
        35, 0,
        35, 0);

    gfx->begin();
    gfx->setRotation(FriendBoxConfig::DISPLAY_ROTATION);
    gfx->fillScreen(COLOR_BG);
}

void FriendBoxDisplay::drawCentered(const String &text,
                                    int16_t y,
                                    uint8_t size,
                                    uint16_t color) {
    if (!gfx) {
        return;
    }

    // Built-in Arduino GFX font is approximately 6 px wide per character at size 1.
    const int16_t estimatedWidth = static_cast<int16_t>(text.length() * 6 * size);
    int16_t x = (gfx->width() - estimatedWidth) / 2;
    if (x < 0) {
        x = 0;
    }

    gfx->setTextSize(size);
    gfx->setTextColor(color, COLOR_BG);
    gfx->setCursor(x, y);
    gfx->print(text);
}

void FriendBoxDisplay::drawStatusDot(int16_t x, int16_t y, bool on) {
    gfx->fillCircle(x, y, 4, on ? COLOR_OK : COLOR_BAD);
}

void FriendBoxDisplay::showBoot(const char *deviceId) {
    gfx->fillScreen(COLOR_BG);
    drawCentered("FRIENDBOX", 90, 3, COLOR_ACCENT);
    drawCentered(String("BOX ") + deviceId, 130, 2, COLOR_TEXT);
    drawCentered("starting...", 180, 1, COLOR_MUTED);
}

void FriendBoxDisplay::showWifiSetup(const char *apName, const char *password) {
    gfx->fillScreen(COLOR_BG);
    drawCentered("WI-FI SETUP", 38, 2, COLOR_WARM);

    gfx->setTextColor(COLOR_TEXT, COLOR_BG);
    gfx->setTextSize(1);
    gfx->setCursor(10, 86);
    gfx->println("If this box is not already");
    gfx->setCursor(10, 100);
    gfx->println("configured, join:");

    drawCentered(apName, 132, 2, COLOR_ACCENT);

    gfx->setTextSize(1);
    gfx->setTextColor(COLOR_TEXT, COLOR_BG);
    gfx->setCursor(10, 172);
    gfx->print("password: ");
    gfx->println(password);

    gfx->setCursor(10, 204);
    gfx->println("Then choose the home Wi-Fi");
    gfx->setCursor(10, 218);
    gfx->println("network in the popup page.");

    gfx->setTextColor(COLOR_MUTED, COLOR_BG);
    gfx->setCursor(10, 260);
    gfx->println("Manual page: 192.168.4.1");
}

void FriendBoxDisplay::showHome(const char *deviceId,
                                const char *selectedMessage,
                                size_t selectedIndex,
                                size_t messageCount,
                                bool wifiConnected,
                                bool mqttConnected) {
    gfx->fillScreen(COLOR_BG);

    gfx->setTextColor(COLOR_TEXT, COLOR_BG);
    gfx->setTextSize(2);
    gfx->setCursor(8, 10);
    gfx->print("FriendBox ");
    gfx->println(deviceId);

    drawStatusDot(12, 46, wifiConnected);
    gfx->setTextSize(1);
    gfx->setTextColor(COLOR_MUTED, COLOR_BG);
    gfx->setCursor(22, 42);
    gfx->print("Wi-Fi");

    drawStatusDot(84, 46, mqttConnected);
    gfx->setCursor(94, 42);
    gfx->print("friend link");

    drawCentered("SEND", 92, 1, COLOR_MUTED);
    drawCentered(selectedMessage, 126, 3, mqttConnected ? COLOR_ACCENT : COLOR_MUTED);

    const String counter = String(selectedIndex + 1) + "/" + String(messageCount);
    drawCentered(counter, 180, 1, COLOR_MUTED);

    gfx->drawFastHLine(10, 214, gfx->width() - 20, COLOR_MUTED);
    drawCentered("tap = next", 236, 1, COLOR_TEXT);
    drawCentered("hold = send", 256, 1, COLOR_TEXT);

    if (!mqttConnected) {
        drawCentered("waiting for connection", 292, 1, COLOR_BAD);
    }
}

void FriendBoxDisplay::showIncoming(const String &message) {
    gfx->fillScreen(COLOR_BG);
    drawCentered("FROM FRIEND", 62, 2, COLOR_WARM);
    drawCentered(message, 126, 3, COLOR_TEXT);
    drawCentered("received", 196, 1, COLOR_MUTED);
}

void FriendBoxDisplay::showSent(const char *message) {
    gfx->fillScreen(COLOR_BG);
    drawCentered("SENT", 80, 3, COLOR_OK);
    drawCentered(message, 140, 2, COLOR_TEXT);
}

void FriendBoxDisplay::showNotice(const char *title, const char *line1, const char *line2) {
    gfx->fillScreen(COLOR_BG);
    drawCentered(title, 70, 2, COLOR_WARM);
    drawCentered(line1, 130, 1, COLOR_TEXT);
    if (line2) {
        drawCentered(line2, 152, 1, COLOR_TEXT);
    }
}

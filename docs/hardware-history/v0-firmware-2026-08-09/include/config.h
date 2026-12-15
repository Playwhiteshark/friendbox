#pragma once

#include <Arduino.h>

namespace FriendBoxConfig {

// ---------- Hardware ----------
constexpr uint8_t PIN_DISPLAY_POWER = 15;
constexpr uint8_t PIN_BACKLIGHT = 38;
constexpr uint8_t PIN_MAIN_BUTTON = 1;   // External momentary button: GPIO1 -> button -> GND
constexpr uint8_t PIN_STATUS_LED = 2;    // Optional LED: GPIO2 -> 330R -> LED -> GND
constexpr bool USE_STATUS_LED = true;

// Change to 2 if your installed screen ends up upside-down.
constexpr uint8_t DISPLAY_ROTATION = 0;

// ---------- Button timings ----------
constexpr uint32_t BUTTON_DEBOUNCE_MS = 30;
constexpr uint32_t BUTTON_LONG_PRESS_MS = 650;
constexpr uint32_t WIFI_RESET_HOLD_MS = 5000;

// ---------- UI timings ----------
constexpr uint32_t SENT_SCREEN_MS = 1200;
constexpr uint32_t INCOMING_SCREEN_MS = 4500;

// ---------- Network ----------
constexpr uint32_t MQTT_RETRY_MS = 5000;
constexpr uint32_t WIFI_RETRY_MS = 10000;
constexpr uint32_t NTP_TIMEOUT_MS = 15000;
constexpr char WIFI_SETUP_PASSWORD[] = "friendbox"; // 8+ chars required by WiFi AP security

// ---------- Device identity ----------
#if defined(FRIENDBOX_BOX_A) && defined(FRIENDBOX_BOX_B)
#error "Choose only one FriendBox environment: box_a OR box_b"
#elif defined(FRIENDBOX_BOX_A)
constexpr char DEVICE_ID[] = "A";
constexpr char PEER_ID[] = "B";
#elif defined(FRIENDBOX_BOX_B)
constexpr char DEVICE_ID[] = "B";
constexpr char PEER_ID[] = "A";
#else
#error "Build with PlatformIO environment box_a or box_b"
#endif

// ---------- First-version canned messages ----------
// Keep these short for the tiny display. Add/remove entries freely later.
constexpr const char *PRESET_MESSAGES[] = {
    "HELLO",
    "POKE",
    "MISS YOU",
    "CALL ME",
};

constexpr size_t PRESET_MESSAGE_COUNT =
    sizeof(PRESET_MESSAGES) / sizeof(PRESET_MESSAGES[0]);

} // namespace FriendBoxConfig

#include <Arduino.h>

#include "button.h"
#include "config.h"
#include "display.h"
#include "hardware.h"
#include "network.h"

namespace {
Hardware hardware;
Button mainButton(FriendBoxConfig::PIN_MAIN_BUTTON);
FriendBoxDisplay screen;
FriendBoxNetwork network;

size_t selectedMessage = 0;

bool overlayActive = false;
uint32_t overlayUntilMs = 0;

String pendingIncoming;
bool incomingWaiting = false;

bool lastWifiConnected = false;
bool lastMqttConnected = false;

char wifiSetupApName[32] = {0};

bool timeReached(uint32_t targetMs) {
    return static_cast<int32_t>(millis() - targetMs) >= 0;
}

void showHome() {
    screen.showHome(
        FriendBoxConfig::DEVICE_ID,
        FriendBoxConfig::PRESET_MESSAGES[selectedMessage],
        selectedMessage,
        FriendBoxConfig::PRESET_MESSAGE_COUNT,
        network.wifiConnected(),
        network.mqttConnected());
}

void showTemporarySent(const char *message) {
    screen.showSent(message);
    overlayActive = true;
    overlayUntilMs = millis() + FriendBoxConfig::SENT_SCREEN_MS;
}

void showTemporaryIncoming(const String &message) {
    screen.showIncoming(message);
    hardware.flashLed(220);
    overlayActive = true;
    overlayUntilMs = millis() + FriendBoxConfig::INCOMING_SCREEN_MS;
}

void onIncomingMessage(const String &message) {
    // MQTT callback occurs during network.loop(). Defer screen work until the
    // normal application section of loop() to keep networking code independent.
    pendingIncoming = message;
    incomingWaiting = true;
}

bool resetWifiIfHeldAtBoot() {
    if (!mainButton.isPressed()) {
        return false;
    }

    screen.showNotice("WI-FI RESET", "keep holding button", "5 seconds...");

    const uint32_t started = millis();
    while ((millis() - started) < FriendBoxConfig::WIFI_RESET_HOLD_MS) {
        if (!mainButton.isPressed()) {
            screen.showNotice("CANCELLED", "Wi-Fi was not reset");
            delay(700);
            return false;
        }
        delay(20);
    }

    screen.showNotice("RESETTING", "forgetting saved Wi-Fi");
    network.resetWifiSettings();
    delay(500);
    ESP.restart();
    return true;
}
} // namespace

void setup() {
    Serial.begin(115200);
    delay(100);

    hardware.begin();
    mainButton.begin();
    screen.begin();
    screen.showBoot(FriendBoxConfig::DEVICE_ID);

    snprintf(wifiSetupApName,
             sizeof(wifiSetupApName),
             "FriendBox-%s-Setup",
             FriendBoxConfig::DEVICE_ID);

    resetWifiIfHeldAtBoot();

    delay(500);
    screen.showWifiSetup(wifiSetupApName, FriendBoxConfig::WIFI_SETUP_PASSWORD);

    if (!network.connectWifi(wifiSetupApName, FriendBoxConfig::WIFI_SETUP_PASSWORD)) {
        screen.showNotice("WI-FI FAILED", "restart and try again");
        delay(3000);
        ESP.restart();
    }

    screen.showNotice("CONNECTED", "setting up friend link");

    network.setMessageHandler(onIncomingMessage);
    network.beginMqtt();

    lastWifiConnected = network.wifiConnected();
    lastMqttConnected = network.mqttConnected();
    hardware.setConnected(lastMqttConnected);

    showHome();
}

void loop() {
    network.loop();
    hardware.update();

    const bool wifiNow = network.wifiConnected();
    const bool mqttNow = network.mqttConnected();

    if (mqttNow != lastMqttConnected) {
        hardware.setConnected(mqttNow);
    }

    if (incomingWaiting) {
        incomingWaiting = false;
        showTemporaryIncoming(pendingIncoming);
    }

    const ButtonEvent event = mainButton.update();

    if (!overlayActive) {
        if (event == ButtonEvent::ShortPress) {
            selectedMessage = (selectedMessage + 1) % FriendBoxConfig::PRESET_MESSAGE_COUNT;
            showHome();
        } else if (event == ButtonEvent::LongPress) {
            const char *message = FriendBoxConfig::PRESET_MESSAGES[selectedMessage];
            if (network.sendMessage(message)) {
                hardware.flashLed(180);
                showTemporarySent(message);
            } else {
                screen.showNotice("NOT SENT", "friend link is offline");
                overlayActive = true;
                overlayUntilMs = millis() + 1600;
            }
        }
    }

    if (overlayActive && timeReached(overlayUntilMs)) {
        overlayActive = false;
        showHome();
    }

    if (!overlayActive && (wifiNow != lastWifiConnected || mqttNow != lastMqttConnected)) {
        showHome();
    }

    lastWifiConnected = wifiNow;
    lastMqttConnected = mqttNow;

    delay(2);
}

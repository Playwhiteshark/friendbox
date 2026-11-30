#include "network.h"

#include <WiFi.h>
#include <WiFiManager.h>
#include <time.h>

#include "config.h"
#include "root_ca.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Missing include/secrets.h. Copy include/secrets.example.h to include/secrets.h and fill it in."
#endif

FriendBoxNetwork *FriendBoxNetwork::_instance = nullptr;

FriendBoxNetwork::FriendBoxNetwork() : _mqtt(_secureClient) {
    _instance = this;
}

void FriendBoxNetwork::setMessageHandler(FriendBoxMessageHandler handler) {
    _messageHandler = handler;
}

bool FriendBoxNetwork::connectWifi(const char *setupApName, const char *setupApPassword) {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    WiFiManager wm;
    wm.setDebugOutput(false);
    wm.setClass("invert");
    wm.setConnectTimeout(20);

    const bool ok = wm.autoConnect(setupApName, setupApPassword);
    if (!ok || WiFi.status() != WL_CONNECTED) {
        return false;
    }

    return true;
}

void FriendBoxNetwork::buildTopics() {
    snprintf(_inboxTopic,
             sizeof(_inboxTopic),
             "friendbox/%s/in/%s",
             FRIENDBOX_PAIR_ID,
             FriendBoxConfig::DEVICE_ID);

    snprintf(_outboxTopic,
             sizeof(_outboxTopic),
             "friendbox/%s/in/%s",
             FRIENDBOX_PAIR_ID,
             FriendBoxConfig::PEER_ID);

    const uint64_t chipId = ESP.getEfuseMac();
    snprintf(_mqttClientId,
             sizeof(_mqttClientId),
             "friendbox-%s-%06llX",
             FriendBoxConfig::DEVICE_ID,
             static_cast<unsigned long long>(chipId & 0xFFFFFFULL));
}

bool FriendBoxNetwork::syncClock() {
    // TLS certificate validation is safest when the ESP32 has real time.
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");

    const uint32_t started = millis();
    while ((millis() - started) < FriendBoxConfig::NTP_TIMEOUT_MS) {
        const time_t now = time(nullptr);
        if (now > 1700000000) { // safely after 2023
            return true;
        }
        delay(200);
    }

    return false;
}

void FriendBoxNetwork::beginMqtt() {
    buildTopics();

    if (!syncClock()) {
        Serial.println("Warning: NTP time sync timed out; TLS may fail until the clock is valid.");
    }

    _secureClient.setCACert(FRIENDBOX_ROOT_CA);

    _mqtt.setServer(FRIENDBOX_MQTT_HOST, FRIENDBOX_MQTT_PORT);
    _mqtt.setCallback(mqttCallbackThunk);
    _mqtt.setBufferSize(256);
    _mqtt.setKeepAlive(30);
}

bool FriendBoxNetwork::connectMqtt() {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    const bool connected = _mqtt.connect(
        _mqttClientId,
        FRIENDBOX_MQTT_USERNAME,
        FRIENDBOX_MQTT_PASSWORD);

    if (!connected) {
        Serial.print("MQTT connect failed, state=");
        Serial.println(_mqtt.state());
        return false;
    }

    if (!_mqtt.subscribe(_inboxTopic)) {
        Serial.println("MQTT subscribe failed");
        _mqtt.disconnect();
        return false;
    }

    Serial.print("MQTT connected. Inbox: ");
    Serial.println(_inboxTopic);
    return true;
}

void FriendBoxNetwork::loop() {
    const uint32_t now = millis();

    if (WiFi.status() != WL_CONNECTED) {
        if (_mqtt.connected()) {
            _mqtt.disconnect();
        }

        if (static_cast<int32_t>(now - _nextWifiAttemptMs) >= 0) {
            _nextWifiAttemptMs = now + FriendBoxConfig::WIFI_RETRY_MS;
            WiFi.reconnect();
        }
        return;
    }

    if (!_mqtt.connected()) {
        if (static_cast<int32_t>(now - _nextMqttAttemptMs) >= 0) {
            _nextMqttAttemptMs = now + FriendBoxConfig::MQTT_RETRY_MS;
            connectMqtt();
        }
        return;
    }

    _mqtt.loop();
}

bool FriendBoxNetwork::sendMessage(const char *message) {
    if (!_mqtt.connected()) {
        return false;
    }

    // PubSubClient publishes QoS 0. This v0 intentionally does not add
    // acknowledgements/history yet; online-to-online messaging stays simple.
    return _mqtt.publish(_outboxTopic, message, false);
}

void FriendBoxNetwork::mqttCallbackThunk(char *topic, byte *payload, unsigned int length) {
    if (_instance) {
        _instance->onMqttMessage(topic, payload, length);
    }
}

void FriendBoxNetwork::onMqttMessage(char *topic, byte *payload, unsigned int length) {
    if (strcmp(topic, _inboxTopic) != 0) {
        return;
    }

    // Keep the first version deliberately tiny and bounded.
    constexpr unsigned int MAX_MESSAGE_LEN = 63;
    const unsigned int copyLen = min(length, MAX_MESSAGE_LEN);

    char buffer[MAX_MESSAGE_LEN + 1];
    memcpy(buffer, payload, copyLen);
    buffer[copyLen] = '\0';

    Serial.print("Received: ");
    Serial.println(buffer);

    if (_messageHandler) {
        _messageHandler(String(buffer));
    }
}

bool FriendBoxNetwork::wifiConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

bool FriendBoxNetwork::mqttConnected() const {
    return _mqtt.connected();
}

void FriendBoxNetwork::resetWifiSettings() {
    WiFiManager wm;
    wm.resetSettings();
    WiFi.disconnect(true, true);
}

const char *FriendBoxNetwork::inboxTopic() const {
    return _inboxTopic;
}

const char *FriendBoxNetwork::outboxTopic() const {
    return _outboxTopic;
}

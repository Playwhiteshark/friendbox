#pragma once

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>

using FriendBoxMessageHandler = void (*)(const String &message);

class FriendBoxNetwork {
public:
    FriendBoxNetwork();

    bool connectWifi(const char *setupApName, const char *setupApPassword);
    void beginMqtt();
    void loop();

    bool sendMessage(const char *message);
    void setMessageHandler(FriendBoxMessageHandler handler);

    bool wifiConnected() const;
    bool mqttConnected() const;

    void resetWifiSettings();

    const char *inboxTopic() const;
    const char *outboxTopic() const;

private:
    static FriendBoxNetwork *_instance;
    static void mqttCallbackThunk(char *topic, byte *payload, unsigned int length);

    void onMqttMessage(char *topic, byte *payload, unsigned int length);
    bool connectMqtt();
    bool syncClock();
    void buildTopics();

    WiFiClientSecure _secureClient;
    PubSubClient _mqtt;
    FriendBoxMessageHandler _messageHandler = nullptr;

    char _inboxTopic[96] = {0};
    char _outboxTopic[96] = {0};
    char _mqttClientId[64] = {0};

    uint32_t _nextMqttAttemptMs = 0;
    uint32_t _nextWifiAttemptMs = 0;
};

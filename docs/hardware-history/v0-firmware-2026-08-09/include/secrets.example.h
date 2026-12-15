#pragma once

// 1. Copy this file to: include/secrets.h
// 2. Fill in your HiveMQ Cloud values.
// 3. Use the SAME values on both FriendBoxes.
//
// Wi-Fi credentials are NOT stored here. They are entered on the FriendBox
// captive setup portal the first time each device boots.

#define FRIENDBOX_MQTT_HOST "your-cluster.s1.eu.hivemq.cloud"
#define FRIENDBOX_MQTT_PORT 8883
#define FRIENDBOX_MQTT_USERNAME "your_username"
#define FRIENDBOX_MQTT_PASSWORD "your_password"

// Any private/random string shared only by this pair of boxes.
// It becomes part of the MQTT topic, e.g. friendbox/my-pair-7f21/in/A
#define FRIENDBOX_PAIR_ID "change-me-to-a-random-pair-id"

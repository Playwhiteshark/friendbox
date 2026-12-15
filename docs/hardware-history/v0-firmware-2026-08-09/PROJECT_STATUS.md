# Project status

This is the intentionally minimal **FriendBox v0** firmware.

## Implemented

- T-Display-S3 power and ST7789 display initialization
- external GPIO1 momentary button with debounce / short / long press
- optional GPIO2 status LED
- Wi-Fi captive-portal provisioning with WiFiManager
- MQTT over TLS using HiveMQ Cloud credentials
- one shared codebase for Box A and Box B
- canned-message selection, send, receive, display
- Wi-Fi and MQTT reconnect attempts
- hold-the-button-at-boot Wi-Fi reset

## Deliberately not implemented yet

- pets/shared state
- custom text entry
- message history
- delivery acknowledgements / offline queue
- OTA firmware update
- batteries/power management
- sounds/haptics
- animations beyond simple screens

## Validation performed here

The source for **both `box_a` and `box_b` configurations** has been run through a C++ syntax check using local API-shaped stubs for the Arduino/ESP32 libraries. The exact T-Display-S3 Arduino_GFX constructor/pin mapping was cross-checked against the official LILYGO example and Arduino_GFX declarations.

A real PlatformIO embedded build and flash could not be run in this environment because the required embedded toolchain/packages are not installed locally. The first real validation should therefore be a build/upload to the actual T-Display-S3.

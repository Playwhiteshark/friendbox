# Third-party references and dependencies

FriendBox's application code is small and project-specific. It follows established patterns from these projects instead of reinventing board/network setup.

## LILYGO T-Display-S3

- Repository: `Xinyuan-LilyGO/T-Display-S3`
- License: MIT
- Used as the hardware authority for pin assignments, GPIO15 power-enable behavior, and the Arduino_GFX display bus/driver constructor.

The short display initialization in `src/display.cpp` intentionally mirrors the official `Arduino_GFXDemo` hardware setup because those values describe the fixed onboard wiring.

## Arduino_GFX

- Repository: `moononournation/Arduino_GFX`
- Used as a dependency; its source is not copied into this repo.

## WiFiManager

- Repository: `tzapu/WiFiManager`
- License: MIT
- The Wi-Fi provisioning flow uses the library's standard `autoConnect()` captive-portal pattern.

## PubSubClient

- Repository: `knolleary/pubsubclient`
- License: MIT
- The MQTT connection/reconnect/publish/subscribe flow follows its normal usage pattern.

## HiveMQ Cloud ESP32 TLS example

HiveMQ's public ESP32 examples demonstrate `WiFiClientSecure + PubSubClient`, port 8883, username/password authentication, and the ISRG Root X1 CA certificate. FriendBox uses the same standard TLS building blocks but wraps them in its own small network module.

## TamaFi (conceptual architecture reference)

- Repository: `cifertech/TamaFi`
- License: MIT
- Similarity: ESP32-S3 + ST7789 + physical buttons in a tiny handheld/Tamagotchi-style device.
- FriendBox borrows the *idea* of separating main logic/UI/hardware responsibilities and keeping runtime work non-blocking. No TamaFi source code is copied into FriendBox.

## Other MQTT ESP32 examples

Simple ESP32 MQTT publish/subscribe projects were reviewed for reconnect/topic patterns. FriendBox intentionally avoids the larger JSON/state/LWT machinery found in more feature-complete examples until the basic two-box path is proven.

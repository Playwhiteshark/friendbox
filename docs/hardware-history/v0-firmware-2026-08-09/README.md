# FriendBox v0

A deliberately small two-device Internet messenger for the **LILYGO T-Display-S3**.

This first version does only the essentials:

- handles the T-Display-S3 screen/power pins
- handles one external momentary button on GPIO1
- optionally handles one LED on GPIO2
- provisions Wi-Fi with a captive portal
- connects securely to HiveMQ Cloud over MQTT/TLS
- sends one of a few canned messages to the other FriendBox
- receives and displays messages from the other FriendBox
- reconnects Wi-Fi/MQTT after interruptions

No pet/shared state, OTA, battery code, message history, or custom keyboard yet.

## Controls

On the normal home screen:

- **short press**: next message
- **long press**: send selected message

Default messages:

- HELLO
- POKE
- MISS YOU
- CALL ME

To erase saved Wi-Fi, hold the external button while powering/resetting the box and keep holding for 5 seconds.

## Wiring

Required button:

```text
GPIO1 -------- momentary normally-open button -------- GND
```

Optional LED:

```text
GPIO2 -------- 330 ohm -------- LED -------- GND
```

See [`docs/WIRING.md`](docs/WIRING.md).

## Build

### 1. Configure secrets

Edit `include/secrets.h` and fill in the HiveMQ Cloud hostname, username, password, and a private/random pair ID. `include/secrets.example.h` is a clean template you can copy back from if needed.

### 2. Flash the two boxes

Use PlatformIO environment:

```text
box_a
```

for one board, and:

```text
box_b
```

for the other.

Both environments compile the same source code; the build flag only swaps device/peer identity.

### 3. Configure Wi-Fi

On first boot the box creates `FriendBox-A-Setup` or `FriendBox-B-Setup` if it does not already know a Wi-Fi network.

Setup AP password:

```text
friendbox
```

Select a **2.4 GHz** Wi-Fi network in the portal.

See [`docs/SETUP.md`](docs/SETUP.md).

## Folder layout

```text
friendbox/
├── include/
│   ├── button.h
│   ├── config.h
│   ├── display.h
│   ├── hardware.h
│   ├── network.h
│   ├── root_ca.h
│   └── secrets.example.h
├── src/
│   ├── button.cpp
│   ├── display.cpp
│   ├── hardware.cpp
│   ├── main.cpp
│   └── network.cpp
├── docs/
│   ├── ARCHITECTURE.md
│   ├── SETUP.md
│   └── WIRING.md
├── platformio.ini
└── THIRD_PARTY.md
```

## Why this code is intentionally boring

The point of v0 is to prove the whole physical path with as few failure modes as possible:

```text
press button
  -> ESP32
  -> Wi-Fi
  -> MQTT/TLS broker
  -> Internet
  -> other ESP32
  -> display
```

Once that works reliably inside the metal tins, richer UI, Morse, acknowledgements, offline queues, OTA and shared-state features can be added without throwing away the basic architecture.

## Known limitation: offline messages

This v0 uses PubSubClient's simple QoS-0 publishing. If you press Send while the other FriendBox is offline, that message can be lost. That is intentional for the first build; delivery acknowledgements/offline queuing should be the next protocol feature if needed.

## References

See [`THIRD_PARTY.md`](THIRD_PARTY.md) for the official LILYGO, WiFiManager, PubSubClient and HiveMQ patterns this project was based on.

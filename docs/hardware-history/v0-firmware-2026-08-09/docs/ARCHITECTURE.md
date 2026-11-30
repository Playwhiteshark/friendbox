# FriendBox v0 architecture

This version intentionally does very little.

```text
Button -> app -> MQTT publish -> HiveMQ Cloud -> MQTT subscription -> peer app -> display
```

Each box subscribes to one inbox:

```text
friendbox/<PAIR_ID>/in/A
friendbox/<PAIR_ID>/in/B
```

Box A publishes to B's inbox; Box B publishes to A's inbox.

Message payloads are plain short strings such as:

```text
HELLO
POKE
MISS YOU
CALL ME
```

There is no JSON protocol yet.

## Modules

- `button.*` — debounced short/long press detection
- `hardware.*` — display power/backlight and optional LED
- `display.*` — T-Display-S3 drawing only
- `network.*` — Wi-Fi provisioning, TLS, MQTT reconnect, publish/subscribe
- `main.cpp` — tiny UI/app state machine

## Deliberate v0 limitations

- PubSubClient publishes QoS 0, so a message sent while the peer is offline may be lost.
- No message history.
- No delivery acknowledgement.
- No OTA updates.
- No custom text entry.
- No pet/shared state.
- No battery management.

These are deliberately postponed until the two-device basic messenger works reliably.

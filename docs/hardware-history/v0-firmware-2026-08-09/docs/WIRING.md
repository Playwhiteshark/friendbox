# FriendBox wiring — v0

This firmware assumes the **factory-soldered-header** LILYGO T-Display-S3.

## Required main button

Use a **normally-open momentary button**.

```text
T-Display-S3 GPIO1  -------- button -------- GND
```

The firmware uses `INPUT_PULLUP`, so no external pull-up resistor is required.

## Optional status LED

```text
T-Display-S3 GPIO2 ---- 330 ohm ---->| ---- GND
                                      LED
```

- LED long leg/anode faces the resistor/GPIO2 side.
- LED short leg/cathode goes to GND.
- 220–470 ohms is fine if 330 ohms is unavailable.
- Set `USE_STATUS_LED = false` in `include/config.h` if you do not install one.

## Power

Power/program through the T-Display-S3 USB-C port.

## Do not connect

- Do not connect the button to 5 V or 3.3 V.
- Do not feed 5 V into GPIO1 or GPIO2.
- Keep all exposed header pins/leads insulated from the metal tin.

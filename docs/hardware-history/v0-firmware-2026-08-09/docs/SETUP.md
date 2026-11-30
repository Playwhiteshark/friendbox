# Software setup

## 1. Install PlatformIO

Install VS Code, then the PlatformIO extension.

## 2. Create MQTT credentials

This first version is configured for a HiveMQ Cloud TLS broker.

Create a HiveMQ Cloud cluster and an MQTT username/password. Copy the cluster hostname.

## 3. Add secrets

Edit `include/secrets.h` (or copy `include/secrets.example.h` over it first), then fill in:

- MQTT host
- MQTT username
- MQTT password
- a random pair ID shared by the two boxes

`include/secrets.h` is ignored by Git.

## 4. Flash Box A

In PlatformIO, select/build/upload environment:

```text
box_a
```

## 5. Flash Box B

Select/build/upload:

```text
box_b
```

That is the only firmware difference between the two devices.

## 6. First-boot Wi-Fi setup

If no Wi-Fi is saved, the screen instructs you to join:

```text
FriendBox-A-Setup
```

or:

```text
FriendBox-B-Setup
```

Password:

```text
friendbox
```

Choose the desired 2.4 GHz Wi-Fi network in the captive portal.

If the portal popup does not appear, browse to `192.168.4.1` while connected to the FriendBox setup network.

## Reset saved Wi-Fi

Hold the external FriendBox button **while powering/resetting the board**. Keep holding for 5 seconds. The box erases saved Wi-Fi and restarts into setup mode.

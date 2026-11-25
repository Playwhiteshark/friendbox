# MQTT broker migration — HiveMQ Serverless retirement

**Status:** Planned; no new broker provisioned or devices migrated yet.  
**Reviewed:** 2026-11-25  
**Internal cutover target:** 2026-12-14 (planning target, not vendor deadline).  
**Hard cutoff:** 2026-12-31; complete migration before this date.

## Why this is necessary

HiveMQ is retiring its Cloud Serverless Free and Pay-As-You-Go plans. Existing clients lose access and the provider deletes cluster data, including retained messages, sessions, credentials and permissions. The existing cluster hostname cannot transfer. No automatic migration is provided.

FriendBox currently uses HiveMQ as its only server-side runtime dependency. Losing it interrupts cross-device messaging (including Poke presets), not the local UI, clock, Wi-Fi configuration, or GitHub HTTPS OTA mechanism. The local inbox in NVS survives a normal firmware update or service-settings change; broker-side undelivered messages do not automatically move.

## Proposed destination (conditional on validation)

Prefer **EMQX Cloud Serverless**: managed MQTT, no self-hosting, 1 million session minutes and 1 GB traffic monthly at a zero spend limit. Two continuously connected boxes use approximately 86,400 session minutes per 30-day month before additional reconnect/session effects. Configure spend limit 0; exceeding the quota stops service and may require manual restart. Confirm current account eligibility, inactivity policy, regional availability, and limits before committing.

**Important compatibility risk:** EMQX Serverless requires TLS SNI and currently lists a fixed two-hour MQTT 3.x session expiry. FriendBox uses MQTT 3.1.1 persistent sessions; offline delivery after two hours may be lost. Do not treat this as a drop-in equivalent. Test and explicitly accept this trade-off or select a broker with suitable session retention. Check queued-message limits, retained metadata support, authorization, and any inactivity shutdown.

Fallback: HiveMQ's Migration license is free for a self-managed Enterprise broker (100 connections/100 messages per second for 12 months, then Lab 25/25), but hosting/operations are our responsibility. Other authenticated managed MQTT services can be evaluated if EMQX fails acceptance; never use a shared public demo broker for private rooms.

## Existing firmware boundaries

- `src/messaging/MqttTransport.cpp`: MQTT 3.1.1, TLS, stable device client ID, clean session false, QoS 1, reconnect; normal messages non-retained.
- `src/messaging/MessagingService.cpp`: retained `room_meta` on the room topic, republished by the room owner on reconnect.
- `src/config/DeviceConfig.*`: MQTT host, TLS port, username/password and room identity in NVS. Existing NVS overrides one-time private bootstrap defaults.
- `src/setup/SetupPortal.cpp`: Advanced service settings can change broker host, port, username/password without creating a new room.
- `include/HiveMqRootCa.h`: current ISRG Root X1 trust anchor; verify new endpoint chain and SNI on real ESP32. Add appropriate trusted public CA support if required; never disable TLS validation.
- `include/LocalServiceConfig.h`: private, gitignored initial provisioning input. Update locally for future boxes; not a migration mechanism for existing devices.
- `src/update/OtaUpdater.cpp`: independent GitHub HTTPS OTA; public firmware must never contain broker passwords. Only explicit releases, not ordinary pushes, trigger device updates.

Keep the current room topic format, room credentials/token, stable IDs and payload schema. No hardware changes or custom backend needed unless validation reveals an unacceptable provider limitation.

## Execution checklist

### 1. Provision and validate a test broker
- [ ] Create a managed test deployment, set spend limit to zero, verify account terms, endpoint and TLS chain.
- [ ] Create credentials privately; scope authorization to the necessary `friendbox/v1/rooms/+/messages` publish/subscribe paths (or narrower room-specific permissions where practical). Verify unauthorized topics are denied.
- [ ] Confirm MQTT 3.1.1, SNI, port 8883, QoS 1, persistent sessions, retained room metadata and provider limits. Test from an MQTT client before changing a device.
- [ ] Decide acceptable offline delivery window based on actual use; test both short disconnects and beyond two hours. Choose an alternative if required.

### 2. Firmware and provisioning
- [ ] Test current ESP32 TLS and MQTT stack against the new endpoint. If necessary, update trust anchors/SNI support while retaining old broker compatibility during transition.
- [ ] Use existing Advanced service settings for a small fleet; preserve room identity and inbox. Only introduce an automated migration if justified by remote access needs, with authenticated/private provisioning, explicit old-host matching, validation before persistence and a recovery path. No passwords in public GitHub releases, logs or issue text.
- [ ] If firmware changes are required, run host tests, project validation, PlatformIO build and hardware tests, then publish an explicit GitHub release. Do not assume OTA changes persisted broker settings.
- [ ] Update local private provisioning defaults and documentation after the destination is confirmed.

### 3. Coordinated cutover
- [ ] Inventory all active boxes and confirm access to their maintenance portal; establish an agreed cutover window. Keep the old cluster operational.
- [ ] Drain old broker queues by reconnecting devices before switching; communicate that cross-broker messages will not deliver during a split deployment.
- [ ] Migrate a test box/pair, then all remaining devices with new endpoint, credentials and TLS settings. Reconnect the room owner to republish retained metadata.
- [ ] Confirm every device is on the same destination, can send/receive, and retains local settings/history. Keep old settings privately for rollback until acceptance; do not delete old cluster prematurely.
- [ ] Monitor actual usage, reconnections and delivery; verify old broker is no longer used. Retire old service after acceptance, before vendor cutoff.

## Acceptance criteria
- Two physical FriendBoxes exchange text, presets/Poke, Morse-composed text and room metadata in both directions.
- Device identity, room token/name, inbox/unread state and user settings survive reboot and migration; no factory reset required.
- TLS hostname/certificate verification remains enabled; incorrect credentials or CA fail safely.
- Reconnect, duplicate handling, QoS 1, retained room metadata, and short/long offline delivery behavior are tested and recorded; any reduced offline window is explicitly accepted.
- No unexpected charges; no public credentials; no remaining devices dependent on retired HiveMQ; GitHub OTA still works.
- Document actual results and update [broker setup](HIVEMQ_SETUP.md) and [local provisioning](LOCAL_PROVISIONING.md) once migration is verified.

## Official references (checked 2026-11-25)
- [HiveMQ Serverless retirement and migration license](https://docs.hivemq.com/hivemq-cloud/serverless-end-of-life.html)
- [EMQX Serverless plans](https://docs.emqx.com/en/cloud/latest/price/plans.html)
- [EMQX spend limit](https://docs.emqx.com/en/cloud/latest/deployments/spend_limit.html)
- [EMQX deployment FAQ (SNI and quota)](https://docs.emqx.com/en/cloud/latest/faq/deploy.html)
- [EMQX quotas and limits (session expiry)](https://docs.emqx.com/en/cloud/latest/create/restriction.html)

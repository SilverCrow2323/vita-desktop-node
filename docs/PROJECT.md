# VitaMon / Vita Desktop Node — Project

## Purpose
Provide a desktop telemetry sender and a PS Vita client for viewing live PC
hardware metrics over a local network.

## Scope
- Desktop Python collector: CPU/GPU names, utilization, temperatures, memory,
  frame-rate telemetry and optional LibreHardwareMonitor sensor data.
- Bounded VMON1 UDP datagrams consumed by the Vita C client.
- Vita UI, protocol parser and language resources.
- Host-side protocol and collector tests; Windows desktop packaging and VitaSDK VPK build.

Out of scope: remote monitoring over the public internet, authenticated telemetry,
cloud accounts, overclocking or remote control of the PC.

## Users and targets
- Desktop users on Windows, Linux and macOS where the relevant sensor APIs exist.
- Sony PS Vita running the VitaSDK application.
- Desktop-to-Vita communication on a trusted local network.

## Architecture
- `server/`: Python collector, GPU/CPU probes, RTSS integration, update checks and desktop GUI.
- `vita/src/`: VMON1 parser, UDP receiver, UI and language support.
- `vita/tests/`: host-compiled C protocol and localization regressions.
- `docs/PROTOCOL.md`: wire format and safety limits.

## Security and localization
- VMON1 is unauthenticated and unencrypted; do not expose it to untrusted networks.
- Bound all network-derived telemetry before parsing; reject malformed/non-finite values.
- Keep hardware identifiers and local endpoints out of public logs.
- Preserve the existing Vita language system; technical documentation is maintained in English.

## Verified status
The repository contains a Python desktop collector, a C Vita client, host tests,
a VMON1 protocol document and separate Windows/Vita build paths. CI can validate
host behavior and compile/package with VitaSDK; it cannot prove sensor accuracy
on every desktop or operation on a physical Vita.

## Release target
Next stable release: a reproducible Windows desktop package plus Vita VPK,
with host tests green and separate manual verification on a desktop and physical Vita.

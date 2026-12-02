# VMON1 wire protocol

VitaMon sends one UTF-8/ASCII-compatible UDP datagram per sample. The current prefix is `VMON1;`; fields are semicolon-separated `key=value` pairs. The parser accepts the bounded field set defined in `vita/src/protocol.c`, ignores unknown keys for forward compatibility, and treats empty, malformed or non-finite numeric values as unavailable.

## Integrity rules

- The complete datagram must fit within `VMON_MAX_LINE - 1` bytes.
- Known fields may occur at most once in a datagram. Duplicate known fields invalidate the whole packet; the caller's previous statistics snapshot remains untouched.
- The parser consumes each numeric field completely and rejects NaN, infinity and negative timestamps.
- CPU core arrays are bounded by `VMON_MAX_CORES`; the receiver never allocates based on packet contents.
- Unknown fields remain ignored so a newer desktop sender can add metadata without breaking older Vita clients.

This is a LAN telemetry protocol, not an authenticated or encrypted transport. Use it only on a trusted local network; do not expose the UDP listener to the public internet.


## Desktop sensor ingestion

LibreHardwareMonitor JSON is treated as an optional local sensor source. VitaMon reads
at most 4 MiB per response, rejects declared lengths outside the limit and rejects
truncated responses. Invalid UTF-8 or JSON is reported as unavailable telemetry.
The LHM endpoint is not authenticated by this project and must remain on a trusted
local network; VMON1 itself is neither authenticated nor encrypted.


## Display text fields

The host, CPU-name and GPU-name fields reject ASCII C0 controls and DEL before updating the snapshot. A malformed display field invalidates the whole datagram, preserving the previous telemetry snapshot. Long printable names remain safely truncated to the fixed destination field capacity.

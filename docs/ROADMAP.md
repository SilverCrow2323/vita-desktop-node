# VitaMon / Vita Desktop Node — Roadmap

## Phase 1 — Protocol and collector safety
- [x] Bound VMON1 datagrams and reject duplicate or non-finite known fields.
- [x] Bound LibreHardwareMonitor JSON responses and reject oversized or truncated payloads.
- [x] Cover collector and protocol edge cases with host tests.

## Phase 2 — Desktop reliability
- [ ] Verify CPU/GPU sensor fallbacks on Windows, Linux and macOS separately.
- [ ] Verify the desktop GUI and packaged executable on supported Windows versions.
- [ ] Document optional RTSS and LibreHardwareMonitor setup with failure behavior.

## Phase 3 — Vita client qualification
- [ ] Build with the pinned VitaSDK toolchain and retain the VPK verification report.
- [ ] Test packet loss, malformed datagrams and reconnect behavior on a physical Vita.
- [ ] Verify language resources and controller navigation on Vita 1000 and PSTV where available.

## Phase 4 — Stable release
- [ ] Publish a reproducible desktop package and VPK after manual desktop/Vita qualification.
- [ ] Record known limitations, supported firmware and protocol compatibility.

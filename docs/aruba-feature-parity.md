# Aruba-inspired feature parity

Scope: open implementations of comparable capabilities, not Aruba proprietary protocol compatibility or trademarked products. All entries are planned unless independently verified.

| Reference capability | Hostap-ISP implementation target |
|---|---|
| Dynamic Segmentation / user roles | RADIUS role mapping, per-user VLAN/QinQ/VXLAN/VRF, nftables policy, CoA |
| User-based tunneling / tunneled forwarding | Per-role local bridge or GRE/GRETAP/VXLAN gateway, redundant gateways, MTU and isolation |
| downloadable user roles | Authenticated policy API, signed/versioned role definitions, cache expiry, deny on missing required policy |
| ClearPass-style NAC integration | Standards-based RADIUS/EAP, accounting, CoA, RadSec, posture-provider API, guest onboarding |
| AirMatch / ARM | Coordinated channel, width and power optimization, DFS constraints, interference telemetry |
| ClientMatch | Client capability/RSSI/load-aware steering using 802.11k/v/r, hysteresis and legacy-client safeguards |
| AirSlice-style application assurance | DSCP/WMM, airtime and TC scheduling, application classification with privacy controls |
| AirGroup | Role-scoped mDNS/DNS-SD discovery proxy, service allowlists, tenant isolation |
| Air Monitor / WIDS | Passive rogue AP and anomalous management-frame detection, dedicated scan radio where supported |
| Central / Instant | Controller-managed and local clustered modes, leader election, configuration versions, ZTP, HA |
| Central analytics / UXI-style assurance | Client association, DHCP, DNS, AAA latency metrics, synthetic probes, alerts and diagnostics |
| MultiZone | Isolated SSID/tenant control domains, separate forwarding gateways and credentials |
| RAP / branch AP | Secure management and data tunnels, local survivability, split forwarding |
| Mesh | 802.11s or supported WDS backhaul, path health and loop protection |
| Guest / captive portal | External portal, vouchers, consent, walled garden, session expiry |
| IoT services | BLE/802.15.4 gateway adapters where hardware permits, device inventory and role policies |
| AP wired ports | Wired 802.1X/MAB, per-port roles, VLAN/trunk, LLDP, PoE telemetry where available |
| Location services | Opt-in RSSI/FTM telemetry, calibrated positioning, retention controls |
| Firmware assurance | Signed images, staged rollout, rollback, secure boot and device identity |

## Delivery order
1. Extend carrier data plane and role policy; test fail-closed behavior and CoA.
2. Add redundant tunnel gateways, service discovery isolation and NAC integration.
3. Add controller/cluster management and telemetry.
4. Add RF optimization, steering, application assurance and passive WIDS.
5. Qualify branch, guest, IoT, location and wired-port capabilities on supported hardware.

Use hostapd, FreeRADIUS, nftables, TC, FRR, Linux Netlink, OpenWrt and existing discovery/telemetry software where practical. No Aruba controller, ClearPass, proprietary tunnel, or downloadable-role wire-format interoperability is claimed. Verify current vendor documentation before model-specific compatibility work.

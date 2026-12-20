# Commercial access point parity backlog

All items below are accepted scope, not claims of implementation. Reuse upstream hostapd and Linux facilities before introducing new code. Each item requires implementation, automated tests and hardware/interoperability qualification where applicable.

## P0: carrier data plane and security
- Complete transactional Netlink backend: link activation, ownership by ifindex, bounded ACK handling, reconciliation, bridge ports, VLAN stacking, VXLAN, IPv4/IPv6 FDB, multicast, split horizon, endpoint failover.
- Dynamic RADIUS QinQ, tagged trunks, VXLAN, multiple VTEPs, QinQ over VXLAN, CoA and disconnect, RadSec, role-based ACLs, tenant isolation.
- DHCP snooping, Option 82, DHCPv6 Interface-ID, IPv4/IPv6 source guard, ARP/ND inspection, RA guard, storm control.
- Per-station TC shaping, DSCP, quotas, accounting, airtime fairness, IPoE, PPPoE passthrough, wholesale subscriber isolation.
- Verify WPA2/3, EAP-TLS, SAE, OWE, PMF, PPSK, RADIUS PSK and existing dynamic VLAN behavior.

## P1: fabric and transport
- FRR EVPN/BGP, BFD, VRF, MPLS via Linux/FRR, GRE/GRETAP, L2TPv3, WireGuard management, IPsec protection.
- CAPWAP interoperability, IGMP/MLD snooping, multicast-to-unicast, LLDP, wired 802.1X, four-address/WDS.
- Validate IPv6 underlay, MTU, tunnel health and failover.

## P1: enterprise wireless
- 802.11k/v/r, distributed roaming, band steering, client load balancing, minimum RSSI, automatic channel and power optimization.
- Wi-Fi 6/6E/7 and MLO qualification, mesh (802.11s), Passpoint/Hotspot 2.0, OpenRoaming.
- Rogue AP detection, wireless intrusion detection/prevention (passive detection by default), dedicated scan radio support, spectrum analysis.
- HaLow management/mesh and Bluetooth management where hardware permits.

## P1: management and platform
- Central multi-tenant controller, zero-touch provisioning, heartbeat, remote configuration, rollback, HA.
- REST, gRPC, SNMPv3, NETCONF/YANG, OpenConfig mappings, Prometheus, remote syslog.
- Signed firmware updates, secure boot integration, certificate lifecycle, management isolation.
- RF planning, client experience analytics, floor plans, hardware capability inventory.
- Reuse OpenWrt, FreeRADIUS, radsecproxy, nftables, TC, XDP/eBPF where justified, Kea/odhcpd, lldpd, FRR and Prometheus.

## Acceptance gates
1. Build and unit tests; malformed input and fault injection.
2. Privileged network namespace tests, rollback and shared resource ownership.
3. Authentication and CoA end-to-end; fail closed on incomplete provisioning.
4. Multi-AP hardware, RF, interoperability, throughput and isolation tests.
5. Controller security, upgrade/rollback and HA qualification.

No proprietary vendor protocol compatibility is assumed. Hardware-dependent functions require suitable radios/drivers. Existing custom RADIUS policies remain rejected until safe provisioning and station attachment are verified.

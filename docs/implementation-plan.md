# ISP implementation baseline

Status: planning; no functional changes verified.

## Upstream baseline
Source files already exist in this repository. Verify upstream provenance and build before modifying them.

## Required scope
- Independent package, binaries, configuration, service and control socket; baseline CI and hwsim tests.
- Unified RADIUS policy, dynamic access and tagged trunks, QinQ SVID/CVID, VLAN-to-VXLAN mapping, VNI, multiple IPv4/IPv6 VTEPs, split horizon, tunnel health and failover.
- Dual-stack RADIUS authentication/accounting, cross-family failover, transactional CoA, RadSec (external proxy initially), validated attributes and registered enterprise dictionary.
- Subscriber bandwidth, bursts, quotas, durable accounting, DHCPv4 Option 82 and DHCPv6 Interface-ID relay integration, PPPoE passthrough, IPoE/BNG, VRF, routing policy, walled garden, captive portal and wholesale tenant isolation.
- IPv4/IPv6 source guard, DHCP snooping, ARP and ND inspection, RA and DHCPv6 guard, downloadable ACLs, subscriber and management isolation.
- AP load balancing, band/client steering, airtime fairness, cross-AP policy synchronization, distributed session tracking, VLAN/QinQ/VXLAN mobility, RF management, automatic channel and power optimization, MLO policy and controller-assisted roaming. Reuse upstream 802.11k/v/r.
- Authenticated remote configuration and rollback.

## Acceptance gates
1. Unmodified upstream builds and tests pass.
2. Policy validation and fail-closed provisioning pass namespace and hwsim tests.
3. RADIUS and CoA interoperability, tenant isolation and failover verified.
4. Roaming, accounting recovery and controller outage tests pass.
5. Physical radio validation and package release.

Use kernel forwarding and external FRRouting/BNG/DHCP services where appropriate. No feature is considered implemented until code and tests exist.

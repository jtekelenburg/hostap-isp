# HostAP ISP packaging

Build with `make -C packaging` after preparing `hostapd/.config` using upstream instructions. Stage with `make -C packaging install DESTDIR=/tmp/hostap-isp-stage`.

The configuration is installed as an example, not an active configuration. Copy it to `/etc/hostap-isp/hostap-isp.conf`, configure authentication and regulatory settings, and restrict permissions before starting the service. The service is not enabled automatically. Use `hostap-isp-cli -p /run/hostap-isp` until the compiled CLI default is changed.

Custom installation variables are supported by the staging Makefile; changing paths requires updating the service and configuration accordingly. Native distribution packages, CLI default changes, and coexistence testing remain pending. Do not run two daemons on the same wireless interface.

#!/bin/sh
set -eu
root=${DESTDIR:-}
prefix=${PREFIX:-/usr}
src=${HOSTAPD_BUILD_DIR:-hostapd}
install -D -m 0755 "$src/hostapd" "$root$prefix/sbin/hostap-isp"
install -D -m 0755 "$src/hostapd_cli" "$root$prefix/sbin/hostap-isp-cli"
install -D -m 0644 packaging/hostap-isp/hostap-isp.service "$root$prefix/lib/systemd/system/hostap-isp.service"
install -d -m 0750 "$root/etc/hostap-isp" "$root/var/lib/hostap-isp"

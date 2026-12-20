PREFIX ?= /usr
SBINDIR ?= $(PREFIX)/sbin
SYSCONFDIR ?= /etc/hostap-isp
DAEMON_NAME ?= hostap-isp
CLI_NAME ?= hostap-isp-cli
CONFIG_FILE ?= hostap-isp.conf
SYSTEMD_DIR ?= /usr/lib/systemd/system
DESTDIR ?=
.PHONY: all install
all:
	$(MAKE) -C ../hostapd hostapd hostapd_cli
install:
	install -Dm755 ../hostapd/hostapd $(DESTDIR)$(SBINDIR)/$(DAEMON_NAME)
	install -Dm755 ../hostapd/hostapd_cli $(DESTDIR)$(SBINDIR)/$(CLI_NAME)
	install -Dm644 config/hostap-isp.conf $(DESTDIR)$(SYSCONFDIR)/$(CONFIG_FILE).example
	install -Dm644 systemd/hostap-isp.service $(DESTDIR)$(SYSTEMD_DIR)/hostap-isp.service

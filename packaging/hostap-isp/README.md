# Independent installation
Build upstream hostapd and hostapd_cli using the normal hostapd Makefile, then run from repository root:
`sudo sh packaging/hostap-isp/install.sh`
Create /etc/hostap-isp/hostap-isp.conf with ctrl_interface=/run/hostap-isp and appropriate wireless settings. Use hostap-isp-cli -p /run/hostap-isp. Do not run both daemons on the same radio. The installer renames installed binaries, not upstream build targets. CONFIG_HOSTAP_ISP and custom networking directives are reserved for future implementation. This packaging has not been built or tested.

Name: hostap-isp
Version: 0.1.0
Release: 1%{?dist}
Summary: ISP wireless access point daemon
License: BSD-3-Clause
Source0: %{name}-%{version}.tar.gz
BuildRequires: gcc, make, pkgconfig, openssl-devel, libnl3-devel
%description
Custom distribution of hostapd.
%prep
%autosetup
%build
cp hostapd/defconfig hostapd/.config
make -C packaging
%install
make -C packaging install DESTDIR=%{buildroot}
%files
%license COPYING
/usr/sbin/hostap-isp
/usr/sbin/hostap-isp-cli
%config(noreplace) /etc/hostap-isp/hostap-isp.conf.example
/usr/lib/systemd/system/hostap-isp.service

/* SPDX-License-Identifier: BSD-3-Clause */
#ifndef ISP_NETWORK_POLICY_H
#define ISP_NETWORK_POLICY_H
#include <stdint.h>
#include <stddef.h>
#include <sys/socket.h>
#define ISP_MAX_TAGS 64
#define ISP_MAX_VTEPS 64
enum isp_mode { ISP_ACCESS, ISP_TRUNK, ISP_QINQ, ISP_VXLAN, ISP_QINQ_VXLAN };
struct isp_vtep { int family; uint8_t address[16]; uint16_t port; };
struct isp_policy {
 enum isp_mode mode;
 uint16_t cvid, svid, native_vlan, outer_tpid, inner_tpid;
 uint16_t tags[ISP_MAX_TAGS];
 size_t tag_count;
 uint32_t vni;
 struct isp_vtep remotes[ISP_MAX_VTEPS];
 size_t remote_count;
 uint64_t upload_bps, download_bps, quota_bytes;
};
int isp_policy_validate(const struct isp_policy *p);
#endif

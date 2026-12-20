/* SPDX-License-Identifier: BSD-3-Clause */
#ifndef ISP_NETLINK_BACKEND_H
#define ISP_NETLINK_BACKEND_H
#include "provision.h"
struct isp_netlink { int fd; uint32_t seq; };
int isp_netlink_open(struct isp_netlink *);
void isp_netlink_close(struct isp_netlink *);
struct isp_backend isp_netlink_backend(struct isp_netlink *);
#endif

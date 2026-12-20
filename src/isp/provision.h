/* SPDX-License-Identifier: BSD-3-Clause */
#ifndef ISP_PROVISION_H
#define ISP_PROVISION_H
#include "network_policy.h"
#define ISP_TX_MAX 256
enum isp_resource_type { ISP_RES_BRIDGE, ISP_RES_VLAN, ISP_RES_VXLAN, ISP_RES_FDB, ISP_RES_PORT };
struct isp_resource {
 enum isp_resource_type type;
 char name[16], parent[16];
 uint32_t id;
 uint16_t protocol;
 struct isp_vtep remote;
};
struct isp_backend {
 void *ctx;
 /* acquire must be atomic: on failure no reference is retained.
  * release must retain ownership on failure for later retry. */
 int (*acquire)(void *, const struct isp_resource *);
 int (*release)(void *, const struct isp_resource *);
};
struct isp_transaction {
 struct isp_backend backend;
 struct isp_resource journal[ISP_TX_MAX];
 size_t count;
 int committed;
};
int isp_tx_begin(struct isp_transaction *, const struct isp_backend *);
int isp_tx_acquire(struct isp_transaction *, const struct isp_resource *);
int isp_tx_commit(struct isp_transaction *);
int isp_tx_release(struct isp_transaction *);
#endif

/* SPDX-License-Identifier: BSD-3-Clause */
#include "../../src/isp/resource_registry.h"
#include <assert.h>
static int create(void *ctx,const struct isp_resource *r) {
 (void)r; ++*(int *)ctx; return 0;
}
static int destroy(void *ctx,const struct isp_resource *r) {
 (void)r; --*(int *)ctx; return 0;
}
int main(void) {
 int count=0;
 struct isp_backend kernel={&count,create,destroy}, b;
 struct isp_registry g;
 struct isp_transaction a,c;
 struct isp_resource r={.type=ISP_RES_BRIDGE,.name="ispbr0"};
 assert(!isp_registry_init(&g,&kernel));
 b=isp_registry_backend(&g);
 assert(!isp_tx_begin(&a,&b)); assert(!isp_tx_begin(&c,&b));
 assert(!isp_tx_acquire(&a,&r)); assert(!isp_tx_acquire(&c,&r));
 assert(count==1); assert(!isp_tx_release(&a)); assert(count==1);
 assert(!isp_tx_release(&c)); assert(count==0);
 return 0;
}

/* SPDX-License-Identifier: BSD-3-Clause */
#include "../../src/isp/provision.h"
#include <assert.h>
struct fake { unsigned count; int fail; };
static int acquire(void *ctx,const struct isp_resource *r) {
 struct fake *f=ctx; (void)r; f->count++; return 0;
}
static int release(void *ctx,const struct isp_resource *r) {
 struct fake *f=ctx; (void)r; if(f->fail) return -1; f->count--; return 0;
}
int main(void) {
 struct fake f={0};
 struct isp_backend b={&f,acquire,release};
 struct isp_transaction t;
 struct isp_resource r={.type=ISP_RES_BRIDGE,.name="ispbr0"};
 assert(!isp_tx_begin(&t,&b));
 assert(!isp_tx_acquire(&t,&r));
 assert(!isp_tx_commit(&t));
 assert(isp_tx_acquire(&t,&r));
 f.fail=1; assert(isp_tx_release(&t)); assert(t.count==1 && f.count==1);
 f.fail=0; assert(!isp_tx_release(&t)); assert(!t.count && !f.count);
 return 0;
}

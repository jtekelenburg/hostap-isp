/* SPDX-License-Identifier: BSD-3-Clause */
#include "provision.h"
#include <string.h>
int isp_tx_begin(struct isp_transaction *t, const struct isp_backend *b)
{
 if (!t || !b || !b->acquire || !b->release) return -1;
 memset(t,0,sizeof(*t));
 t->backend=*b;
 return 0;
}
int isp_tx_acquire(struct isp_transaction *t, const struct isp_resource *r)
{
 if (!t || !r || !t->backend.acquire || t->committed ||
     t->count>=ISP_TX_MAX || !r->name[0] ||
     !memchr(r->name,0,sizeof(r->name)) ||
     !memchr(r->parent,0,sizeof(r->parent))) return -1;
 if(t->backend.acquire(t->backend.ctx,r)) return -1;
 t->journal[t->count++]=*r;
 return 0;
}
int isp_tx_commit(struct isp_transaction *t)
{
 if(!t || !t->backend.acquire || t->committed || !t->count) return -1;
 t->committed=1;
 return 0;
}
int isp_tx_release(struct isp_transaction *t)
{
 if(!t || !t->backend.release) return -1;
 /* Stop on failure to preserve dependencies and allow retry. */
 while(t->count) {
   if(t->backend.release(t->backend.ctx,&t->journal[t->count-1])) return -1;
   t->count--;
 }
 t->committed=0;
 return 0;
}

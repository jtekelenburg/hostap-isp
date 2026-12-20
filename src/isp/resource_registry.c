/* SPDX-License-Identifier: BSD-3-Clause */
#include "resource_registry.h"
#include <string.h>
static int equal(const struct isp_resource *a,const struct isp_resource *b)
{
 return a->type==b->type && !strcmp(a->name,b->name) &&
 !strcmp(a->parent,b->parent) && a->id==b->id &&
 a->protocol==b->protocol && a->remote.family==b->remote.family &&
 a->remote.port==b->remote.port &&
 !memcmp(a->remote.address,b->remote.address,16);
}
static int acquire(void *ctx,const struct isp_resource *r)
{
 struct isp_registry *g=ctx;
 size_t i,free_slot=ISP_REGISTRY_MAX;
 for(i=0;i<ISP_REGISTRY_MAX;i++) {
   struct isp_registry_entry *e=&g->entries[i];
   if(!e->refs) {if(free_slot==ISP_REGISTRY_MAX) free_slot=i; continue;}
   if(equal(&e->resource,r)) {
     if(e->refs==SIZE_MAX) return -1;
     e->refs++; return 0;
   }
 }
 if(free_slot==ISP_REGISTRY_MAX || g->kernel.acquire(g->kernel.ctx,r)) return -1;
 g->entries[free_slot].resource=*r;
 g->entries[free_slot].refs=1;
 return 0;
}
static int release(void *ctx,const struct isp_resource *r)
{
 struct isp_registry *g=ctx;
 size_t i;
 for(i=0;i<ISP_REGISTRY_MAX;i++) {
   struct isp_registry_entry *e=&g->entries[i];
   if(!e->refs || !equal(&e->resource,r)) continue;
   if(e->refs==1 && g->kernel.release(g->kernel.ctx,r)) return -1;
   e->refs--; return 0;
 }
 return -1;
}
int isp_registry_init(struct isp_registry *g,const struct isp_backend *b)
{
 if(!g || !b || !b->acquire || !b->release) return -1;
 memset(g,0,sizeof(*g)); g->kernel=*b; return 0;
}
struct isp_backend isp_registry_backend(struct isp_registry *g)
{
 return (struct isp_backend){g,acquire,release};
}

/* SPDX-License-Identifier: BSD-3-Clause */
#include "network_policy.h"
#include <string.h>
static int vlan(unsigned v) { return v >= 1 && v <= 4094; }
int isp_policy_validate(const struct isp_policy *p)
{
 size_t i,j;
 int q,x;
 if (!p || p->mode < ISP_ACCESS || p->mode > ISP_QINQ_VXLAN ||
     p->tag_count > ISP_MAX_TAGS || p->remote_count > ISP_MAX_VTEPS) return -1;
 q = p->mode == ISP_QINQ || p->mode == ISP_QINQ_VXLAN;
 x = p->mode == ISP_VXLAN || p->mode == ISP_QINQ_VXLAN;
 if ((p->cvid && !vlan(p->cvid)) || (p->native_vlan && !vlan(p->native_vlan))) return -1;
 if (q && (!vlan(p->svid) || !vlan(p->cvid) ||
     (p->outer_tpid != 0x88a8 && p->outer_tpid != 0x8100) || p->inner_tpid != 0x8100)) return -1;
 if (!q && p->svid) return -1;
 if (p->mode == ISP_TRUNK && !p->tag_count) return -1;
 if (p->mode != ISP_TRUNK && (p->tag_count || p->native_vlan)) return -1;
 for (i=0;i<p->tag_count;i++) {
   if (!vlan(p->tags[i])) return -1;
   for(j=0;j<i;j++) if(p->tags[j]==p->tags[i]) return -1;
 }
 if (x && (!p->vni || p->vni > 0xffffff || !p->remote_count)) return -1;
 if (!x && (p->vni || p->remote_count)) return -1;
 for(i=0;i<p->remote_count;i++) {
   const struct isp_vtep *a=&p->remotes[i];
   size_t len;
   static const uint8_t zero[16]={0};
   if(a->family!=AF_INET && a->family!=AF_INET6) return -1;
   len=a->family==AF_INET?4:16;
   if(!a->port || !memcmp(a->address,zero,len)) return -1;
   if(a->family==AF_INET && (a->address[0]>=224 || a->address[0]==127 || a->address[0]==0)) return -1;
   if(a->family==AF_INET6 && a->address[0]==0xff) return -1;
   for(j=0;j<i;j++) if(a->family==p->remotes[j].family && a->port==p->remotes[j].port && !memcmp(a->address,p->remotes[j].address,len)) return -1;
 }
 return 0;
}

/* SPDX-License-Identifier: BSD-3-Clause */
#include "utils/includes.h"
#include "utils/common.h"
#include "radius/radius.h"
#include "radius_policy.h"

static uint64_t read_be(const u8 *p, size_t n)
{
 uint64_t v=0;
 while(n--) v=(v<<8)|*p++;
 return v;
}

int isp_radius_policy(struct radius_msg *msg, uint32_t pen, struct isp_policy *out)
{
 struct isp_policy p={0};
 int untagged=0, tagged[ISP_MAX_TAGS]={0}, i, vlan_result;
 u8 *data=NULL;
 size_t len;
 uint32_t seen=0;
 uint16_t port=4789;
 if (!msg || !out || !pen || radius_msg_get_hdr(msg)->code != RADIUS_CODE_ACCESS_ACCEPT) return -1;
 vlan_result=radius_msg_get_vlanid(msg,&untagged,ISP_MAX_TAGS,tagged);
 if(vlan_result<0) return -1;
 if (vlan_result>0) {
   if(untagged<0 || untagged>4094) return -1;
   p.cvid=untagged;
   for(i=0;i<ISP_MAX_TAGS && tagged[i];i++) {
     if(tagged[i]<1 || tagged[i]>4094) return -1;
     p.tags[p.tag_count++]=tagged[i];
   }
   if(p.tag_count) { p.mode=ISP_TRUNK; p.native_vlan=p.cvid; p.cvid=0; }
 }
 while(radius_msg_get_attr_ptr(msg,RADIUS_ATTR_VENDOR_SPECIFIC,&data,&len,data)==0) {
   const u8 *v=data;
   if(len<4) return -1;
   if(read_be(v,4)!=pen) continue;
   v+=4; len-=4;
   while(len) {
     unsigned t,n;
     uint64_t x;
     if(len<2 || v[1]<2 || v[1]>len) return -1;
     t=v[0]; n=v[1]-2;
     if(t<1 || t>12) return -1;
     if(t!=5 && t!=7 && t!=8) {
       if(seen & (1U<<t)) return -1;
       seen|=1U<<t;
     }
     if(t==7 || t==8) {
       struct isp_vtep *a;
       if(n!=(t==7?4:16) || p.remote_count==ISP_MAX_VTEPS) return -1;
       a=&p.remotes[p.remote_count++];
       a->family=t==7?AF_INET:AF_INET6;
       os_memcpy(a->address,v+2,n);
     } else {
       if(n!=(t>=10?8:4)) return -1;
       x=read_be(v+2,n);
       switch(t) {
       case 1: if(x>ISP_QINQ_VXLAN) return -1; p.mode=x; break;
       case 2: if(x>4094 || !x || (p.cvid && p.cvid!=x)) return -1; p.cvid=x; break;
       case 3: if(x>4094 || !x) return -1; p.svid=x; break;
       case 4: if(x>4094 || (p.native_vlan && p.native_vlan!=x)) return -1; p.native_vlan=x; break;
       case 5: if(x>4094 || !x || p.tag_count==ISP_MAX_TAGS) return -1; p.tags[p.tag_count++]=x; break;
       case 6: if(x>0xffffff || !x) return -1; p.vni=x; break;
       case 9: if(!x || x>65535) return -1; port=x; break;
       case 10: p.upload_bps=x; break;
       case 11: p.download_bps=x; break;
       case 12: p.quota_bytes=x; break;
       }
     }
     len-=v[1]; v+=v[1];
   }
 }
 if(p.mode==ISP_QINQ || p.mode==ISP_QINQ_VXLAN) {p.outer_tpid=0x88a8; p.inner_tpid=0x8100;}
 for(i=0;i<(int)p.remote_count;i++) p.remotes[i].port=port;
 if(isp_policy_validate(&p)) return -1;
 *out=p;
 return 0;
}

int isp_radius_has_vendor(struct radius_msg *msg, uint32_t pen)
{
 u8 *data=NULL;
 size_t len;
 while(radius_msg_get_attr_ptr(msg,RADIUS_ATTR_VENDOR_SPECIFIC,&data,&len,data)==0) {
   if(len<4) return -1;
   if(read_be(data,4)==pen) return 1;
 }
 return 0;
}

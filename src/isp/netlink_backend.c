/* SPDX-License-Identifier: BSD-3-Clause */
#include "netlink_backend.h"
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <net/if.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <linux/if_link.h>
#include <arpa/inet.h>
struct request {
 struct nlmsghdr h;
 struct ifinfomsg i;
 unsigned char attrs[512];
};
static int attr(struct request *q,unsigned type,const void *data,size_t len)
{
 size_t off=NLMSG_ALIGN(q->h.nlmsg_len), n=RTA_LENGTH(len);
 struct rtattr *a;
 if(off+RTA_ALIGN(n)>sizeof(*q)) return -EMSGSIZE;
 a=(struct rtattr *)((char *)q+off);
 a->rta_type=type; a->rta_len=n;
 if(len) memcpy(RTA_DATA(a),data,len);
 q->h.nlmsg_len=off+RTA_ALIGN(n);
 return 0;
}
static struct rtattr *nest(struct request *q,unsigned type)
{
 size_t off=NLMSG_ALIGN(q->h.nlmsg_len);
 if(attr(q,type|NLA_F_NESTED,NULL,0)) return NULL;
 return (struct rtattr *)((char *)q+off);
}
static void endnest(struct request *q,struct rtattr *a)
{
 a->rta_len=(char *)q+q->h.nlmsg_len-(char *)a;
}
static int sendreq(struct isp_netlink *n,struct request *q)
{
 struct sockaddr_nl dst={.nl_family=AF_NETLINK};
 union { struct nlmsghdr align; char buf[8192]; } reply;
 q->h.nlmsg_seq=++n->seq;
 if(sendto(n->fd,q,q->h.nlmsg_len,0,(struct sockaddr *)&dst,sizeof(dst))<0) return -errno;
 for(;;) {
   struct sockaddr_nl from={0};
   socklen_t flen=sizeof(from);
   ssize_t len=recvfrom(n->fd,reply.buf,sizeof(reply.buf),0,(struct sockaddr *)&from,&flen);
   struct nlmsghdr *h;
   if(len<0) {if(errno==EINTR) continue; return -errno;}
   if(!len) return -EIO;
   if(from.nl_pid!=0) continue;
   for(h=(struct nlmsghdr *)reply.buf;NLMSG_OK(h,len);h=NLMSG_NEXT(h,len)) {
     if(h->nlmsg_seq!=q->h.nlmsg_seq) continue;
     if(h->nlmsg_type==NLMSG_ERROR) {
       if(h->nlmsg_len<NLMSG_LENGTH(sizeof(struct nlmsgerr))) return -EPROTO;
       return ((struct nlmsgerr *)NLMSG_DATA(h))->error;
     }
   }
 }
}
static int acquire(void *ctx,const struct isp_resource *r)
{
 struct isp_netlink *n=ctx;
 struct request q={0};
 struct rtattr *info,*data;
 unsigned parent;
 uint16_t vid,proto;
 const char *kind;
 if(!r || !memchr(r->name,0,sizeof(r->name)) || !r->name[0] ||
    !memchr(r->parent,0,sizeof(r->parent))) return -EINVAL;
 if(r->type!=ISP_RES_BRIDGE && r->type!=ISP_RES_VLAN) return -EOPNOTSUPP;
 q.h.nlmsg_len=NLMSG_LENGTH(sizeof(q.i));
 q.h.nlmsg_type=RTM_NEWLINK;
 q.h.nlmsg_flags=NLM_F_REQUEST|NLM_F_ACK|NLM_F_CREATE|NLM_F_EXCL;
 q.i.ifi_family=AF_UNSPEC;
 if(attr(&q,IFLA_IFNAME,r->name,strlen(r->name)+1)) return -EMSGSIZE;
 if(r->type==ISP_RES_VLAN) {
   if(r->id<1 || r->id>4094 || (r->protocol!=0x8100 && r->protocol!=0x88a8)) return -EINVAL;
   parent=if_nametoindex(r->parent);
   if(!parent) return -ENODEV;
   if(attr(&q,IFLA_LINK,&parent,sizeof(parent))) return -EMSGSIZE;
 }
 info=nest(&q,IFLA_LINKINFO);
 kind=r->type==ISP_RES_BRIDGE?"bridge":"vlan";
 if(!info || attr(&q,IFLA_INFO_KIND,kind,strlen(kind)+1)) return -EMSGSIZE;
 if(r->type==ISP_RES_VLAN) {
   data=nest(&q,IFLA_INFO_DATA);
   vid=r->id; proto=htons(r->protocol);
   if(!data || attr(&q,IFLA_VLAN_ID,&vid,sizeof(vid)) ||
      attr(&q,IFLA_VLAN_PROTOCOL,&proto,sizeof(proto))) return -EMSGSIZE;
   endnest(&q,data);
 }
 endnest(&q,info);
 return sendreq(n,&q);
}
static int release(void *ctx,const struct isp_resource *r)
{
 struct request q={0};
 if(!r || (r->type!=ISP_RES_BRIDGE && r->type!=ISP_RES_VLAN)) return -EOPNOTSUPP;
 q.i.ifi_index=if_nametoindex(r->name);
 if(!q.i.ifi_index) return -ENODEV;
 q.h.nlmsg_len=NLMSG_LENGTH(sizeof(q.i));
 q.h.nlmsg_type=RTM_DELLINK;
 q.h.nlmsg_flags=NLM_F_REQUEST|NLM_F_ACK;
 q.i.ifi_family=AF_UNSPEC;
 return sendreq(ctx,&q);
}
int isp_netlink_open(struct isp_netlink *n)
{
 struct sockaddr_nl local={.nl_family=AF_NETLINK};
 if(!n) return -EINVAL;
 n->seq=0;
 n->fd=socket(AF_NETLINK,SOCK_RAW|SOCK_CLOEXEC,NETLINK_ROUTE);
 if(n->fd<0) return -errno;
 if(bind(n->fd,(struct sockaddr *)&local,sizeof(local))) {
   int e=errno; close(n->fd); n->fd=-1; return -e;
 }
 return 0;
}
void isp_netlink_close(struct isp_netlink *n)
{
 if(n && n->fd>=0) {close(n->fd); n->fd=-1;}
}
struct isp_backend isp_netlink_backend(struct isp_netlink *n)
{
 return (struct isp_backend){n,acquire,release};
}

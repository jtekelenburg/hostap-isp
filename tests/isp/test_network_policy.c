/* SPDX-License-Identifier: BSD-3-Clause */
#include "../../src/isp/network_policy.h"
#include <assert.h>
int main(void) {
 struct isp_policy p={0};
 assert(isp_policy_validate(&p)==0);
 p.mode=ISP_QINQ; p.cvid=100; p.svid=200; p.outer_tpid=0x88a8; p.inner_tpid=0x8100;
 assert(isp_policy_validate(&p)==0);
 p.svid=4095; assert(isp_policy_validate(&p)!=0);
 p=(struct isp_policy){0}; p.mode=ISP_TRUNK; p.tags[0]=100; p.tag_count=1;
 assert(isp_policy_validate(&p)==0);
 p.tags[1]=100; p.tag_count=2; assert(isp_policy_validate(&p)!=0);
 p=(struct isp_policy){0}; p.mode=ISP_VXLAN; p.vni=10001; p.remote_count=1;
 p.remotes[0].family=AF_INET6; p.remotes[0].address[0]=0xfd; p.remotes[0].port=4789;
 assert(isp_policy_validate(&p)==0);
 p.vni=0x1000000; assert(isp_policy_validate(&p)!=0);
 return 0;
}

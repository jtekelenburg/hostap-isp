/* SPDX-License-Identifier: BSD-3-Clause */
#ifndef ISP_RADIUS_POLICY_H
#define ISP_RADIUS_POLICY_H
#include "network_policy.h"
struct radius_msg;
/* Call only after upstream RADIUS authentication succeeds.
 * pen must be the operator's authorized enterprise number.
 * Returns 0 on success, -1 on invalid policy. Output unchanged on failure.
 */
int isp_radius_policy(struct radius_msg *msg, uint32_t pen, struct isp_policy *out);
int isp_radius_has_vendor(struct radius_msg *msg, uint32_t pen);
#endif

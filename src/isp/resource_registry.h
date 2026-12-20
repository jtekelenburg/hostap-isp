/* SPDX-License-Identifier: BSD-3-Clause */
#ifndef ISP_RESOURCE_REGISTRY_H
#define ISP_RESOURCE_REGISTRY_H
#include "provision.h"
#define ISP_REGISTRY_MAX 512
struct isp_registry_entry {
 struct isp_resource resource;
 size_t refs;
};
struct isp_registry {
 struct isp_backend kernel;
 struct isp_registry_entry entries[ISP_REGISTRY_MAX];
};
/* Single event-loop owner; callbacks must not reenter the registry. */
int isp_registry_init(struct isp_registry *, const struct isp_backend *);
struct isp_backend isp_registry_backend(struct isp_registry *);
#endif

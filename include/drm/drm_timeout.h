#if __has_include_next(<drm/drm_timeout.h>)
#include_next <drm/drm_timeout.h>
#else
#ifndef __BACKPORT_DRM_TIMEOUT_H__
#define __BACKPORT_DRM_TIMEOUT_H__

#include <linux/jiffies.h>
#include <linux/ktime.h>

#include <drm/drm_utils.h>

#define IDB_DRM_TIMEOUT_BACKPORT
#define drm_timeout_rel_to_jiffies LINUX_BACKPORT(drm_timeout_rel_to_jiffies)

unsigned long drm_timeout_rel_to_jiffies(u64 timeout_nsec);

#endif
#endif

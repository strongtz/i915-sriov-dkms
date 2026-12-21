// SPDX-License-Identifier: MIT
/*
 * Copyright (c) 2026
 *
 * Backport functionality for older kernels
 */

#include <linux/export.h>
#include <linux/jiffies.h>
#include <linux/ktime.h>
#include <linux/math64.h>
#include <linux/sched.h>

#include <drm/drm_timeout.h>

#ifdef IDB_DRM_TIMEOUT_BACKPORT
unsigned long drm_timeout_rel_to_jiffies(u64 timeout_nsec)
{
	u64 secs;
	u32 rem;

	if (timeout_nsec == 0)
		return 0;

	secs = div_u64_rem(timeout_nsec, NSEC_PER_SEC, &rem);
	if (secs >= MAX_JIFFY_OFFSET / HZ)
		return MAX_JIFFY_OFFSET;

	return min_t(u64, MAX_JIFFY_OFFSET,
		     secs_to_jiffies(secs) + nsecs_to_jiffies64(rem) + 1);
}
EXPORT_SYMBOL(drm_timeout_rel_to_jiffies);
#endif

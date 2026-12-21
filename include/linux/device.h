#include_next <linux/device.h>
#ifndef __BACKPORT_LINUX_DEVICE_H__
#define __BACKPORT_LINUX_DEVICE_H__

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 4, 0)
#define devm_kzalloc_obj(dev, p, ...) devm_kzalloc(dev, sizeof(p), GFP_KERNEL)
#endif

#endif

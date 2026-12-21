#include_next <linux/pci_ids.h>
#ifndef __BACKPORT_LINUX_PCI_IDS_H__
#define __BACKPORT_LINUX_PCI_IDS_H__

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 4, 0)
#ifndef PCI_DEVICE_ID_INTEL_ISP_BYT
#define PCI_DEVICE_ID_INTEL_ISP_BYT 0x0f38
#endif
#ifndef PCI_DEVICE_ID_INTEL_ISP_BSW
#define PCI_DEVICE_ID_INTEL_ISP_BSW 0x22b8
#endif
#endif

#endif

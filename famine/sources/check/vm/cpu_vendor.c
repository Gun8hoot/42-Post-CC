
#include "includes/famine.h"
#include "includes/logger.h"
#include <cpuid.h>
#include <string.h>

#define HYPERVISOR_LEAF 0x40000000u

static const char	g_vmVendor[][13] =
{
	"KVMKVMKVM",      // KVM (QEMU/KVM, Firecracker, GCE, Nitro...)
	"TCGTCGTCGTCG",   // QEMU TCG (without KVM)
	"VMwareVMware",   // VMware (ESXi, Workstation, Fusion)
	"Microsoft Hv",   // Hyper-V, WSL2, Azure
	"XenVMMXenVMM",   // Xen, Citrix Hypervisor
	"VBoxVBoxVBox",   // VirtualBox
	"prl hyperv  ",   // Parallels Desktop
	" lrpepyh  vr",   // Parallels Desktop (old version)
	"bhyve bhyve ",   // FreeBSD bhyve
	"ACRNACRNACRN",   // ACRN hypervisor
	"OpenBSDVMM58",   // OpenBSD vmm(4)
	"QNXQVMBSQG  ",   // QNX Hypervisor
};

static inline bool	checkHypervisorByte(void)
{
	unsigned int eax, ebx, ecx, edx;

	__cpuid_count(0x1, 0, eax, ebx, ecx, edx);
	return ( (ecx >> 31 & 1u) != 0 );
}

static void	getHypervisorVendor(char vendor[13])
{
	unsigned int	regs[4];
	size_t			i;
	size_t			j;

	__cpuid(HYPERVISOR_LEAF, regs[0], regs[1], regs[2], regs[3]);
	i = 0;
	while (i < 3)
	{
		j = 0;
		while (j < 4)
		{
			vendor[i * 4 + j] = (char)((regs[i] >> (8 * j)) & 0xFFu);
			j++;
		}
		i++;
	}
	vendor[12] = '\0';
}

static const char	*findVmVendor(const char *vendor)
{
	size_t	i;

	i = 0;
	while (i < sizeof(g_vmVendor) / sizeof(g_vmVendor[0]))
	{
		if (memcmp(vendor, g_vmVendor[i], 12) == 0)
			return (g_vmVendor[i]);
		i++;
	}
	return (NULL);
}

bool	checkCPUVendor(void)
{
	char		vendor[13] = { 0 };
	const char	*vendor_name;
	bool		hypervisor;

	hypervisor = checkHypervisorByte();
	getHypervisorVendor(vendor);
	vendor_name = findVmVendor(vendor);
#ifdef DEBUG
	writeLog(craftLog("[anti-vm] cpuid hypervisor=%d vendor=%.12s (%s)",
		hypervisor, vendor, vendor_name ? vendor_name : "unknown"), LOG_INFO);
#endif
	return (hypervisor || vendor_name != NULL);
}

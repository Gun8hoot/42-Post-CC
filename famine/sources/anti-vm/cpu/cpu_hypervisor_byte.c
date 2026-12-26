
#include "includes/cpu.h"
#include <cpuid.h>

inline bool	checkHypervisorByte(void)
{
	unsigned int eax, ebx, ecx, edx;

	__cpuid_count(0x1, 0, eax, ebx, ecx, edx);
	return ( (ecx >> 31 & 1u) != 0 );
}

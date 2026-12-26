
#include "includes/cpu.h"

#define SAMPLE_NUMBER 101

static void	mergeSamples(u64_t *arr, u64_t *tmp, size_t left, size_t mid, size_t right)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = left;
	j = mid;
	k = left;
	while (i < mid && j < right)
	{
		if (arr[i] <= arr[j])
			tmp[k++] = arr[i++];
		else
			tmp[k++] = arr[j++];
	}
	while (i < mid)
		tmp[k++] = arr[i++];
	while (j < right)
		tmp[k++] = arr[j++];
	i = left;
	while (i < right)
	{
		arr[i] = tmp[i];
		i++;
	}
}

static void	mergeSort(u64_t *arr, u64_t *tmp, size_t left, size_t right)
{
	size_t	mid;

	if (right - left < 2)
		return ;
	mid = left + (right - left) / 2;
	mergeSort(arr, tmp, left, mid);
	mergeSort(arr, tmp, mid, right);
	mergeSamples(arr, tmp, left, mid, right);
}

static u64_t	*sortSample(u64_t *arr)
{
	u64_t	tmp[SAMPLE_NUMBER];

	if (!arr)
		return (NULL);
	mergeSort(arr, tmp, 0, SAMPLE_NUMBER);
	return (arr);
}

/*
 * @name   getRdtsc
 * @brief  This function execute the RDTSC instruction to read (RD) the
 *         timestamp counter (TSC) from the CPU.
 * @return The timestamp since the last cpu reset
 */
static inline u64_t	getRdtsc(void)
{
	u32_t	low, high;

	// Execcute the RDTSC instruction in inline asm
	__asm__ volatile ( "lfence; rdtsc" : "=a"(low), "=d"(high) :: "memory" );
	return (((u64_t)high << 32) | low);
}

/*
 * @name   sampleCPULatency
 * @brief  This function
 */
static u64_t	getSampleCPULatency(void)
{
	u64_t	t0, t1;
	unsigned eax, ebx, ecx, edx;

	t0 = getRdtsc();
	__cpuid(0, eax, ebx, ecx, edx);
	t1 = getRdtsc();
	return(t1 - t0);
}

static bool	initCPULatencyCalculation(cpu_set_t *original_state)
{
	cpu_set_t	cpu;
	int			core = -1;
	// Save the old mask of the CPU
	if (sched_getaffinity(0, sizeof(*original_state), original_state) != 0)
		return (false);

	for (int i = 0 ; i < CPU_SETSIZE ; i++)
	{
		if (CPU_ISSET(i, &cpu))
		{
			core = i;
			break;
		}
	}
	if (core == -1)
		return (false);

	CPU_ZERO(&cpu);
	CPU_SET(core, &cpu);
	return (true);
}


bool calculateCPULatency(void)
{
	cpu_set_t				original_state;
	// struct s_latency_stats	lt_stat = { 0 };
	u64_t					sample[SAMPLE_NUMBER];

	if (!initCPULatencyCalculation(&original_state))
		return (false);

	// Cold start
	for (u8_t i = 0 ; i < 10 ; i++)
		getSampleCPULatency();
	// Take the actual mesurement
	for (u8_t i = 0 ; i < SAMPLE_NUMBER ; i++)
		sample[i] = getSampleCPULatency();

	// Reset the CPU affinity to the old state
	if (sched_setaffinity(0, sizeof(original_state), &original_state) != 0)
		return (false);

	// Sort the samples ascending
	sortSample(sample);


	return (true);
}

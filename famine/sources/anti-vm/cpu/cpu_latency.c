
#include "includes/cpu.h"
#include "includes/types.h"
#include <stddef.h>

/*
 * Valeurs de reference de la mediane de latence de CPUID (leaf 0) en ticks
 * TSC, mesurees sur machine nue (sans hyperviseur) a frequence nominale.
 * La latence d'un CPUID est du meme ordre de grandeur sur toutes les archis
 * x86 (le CPUID est microcode), mais un CPUID execute sous hyperviseur
 * declenche un VM exit et explose ces valeurs (souvent > 1000 ticks).
 * Les valeurs Intel/AMD sont des ordres de grandeur par generation, a
 * recalibrer sur les machines physiques cibles (la valeur AMD family 0x17
 * model 0x20 a ete mesuree a 228 ticks sur un AMD 3015e).
 */
static const struct s_cpu_reference	g_cpu_reference[] =
{
	// --- Intel family 6 ---
	{ .family = 0x06, .model = 0x0F, .midian_tick = 140 }, // Core 2 Merom
	{ .family = 0x06, .model = 0x17, .midian_tick = 140 }, // Core 2 Penryn
	{ .family = 0x06, .model = 0x1A, .midian_tick = 150 }, // Nehalem
	{ .family = 0x06, .model = 0x1C, .midian_tick = 220 }, // Atom Bonnell
	{ .family = 0x06, .model = 0x1E, .midian_tick = 150 }, // Nehalem Lynnfield
	{ .family = 0x06, .model = 0x25, .midian_tick = 150 }, // Westmere
	{ .family = 0x06, .model = 0x2A, .midian_tick = 160 }, // Sandy Bridge
	{ .family = 0x06, .model = 0x2C, .midian_tick = 155 }, // Westmere-EP
	{ .family = 0x06, .model = 0x2D, .midian_tick = 165 }, // Sandy Bridge-E
	{ .family = 0x06, .model = 0x2E, .midian_tick = 155 }, // Nehalem-EX
	{ .family = 0x06, .model = 0x2F, .midian_tick = 165 }, // Westmere-EX
	{ .family = 0x06, .model = 0x3A, .midian_tick = 160 }, // Ivy Bridge
	{ .family = 0x06, .model = 0x3C, .midian_tick = 160 }, // Haswell
	{ .family = 0x06, .model = 0x3D, .midian_tick = 160 }, // Broadwell-U
	{ .family = 0x06, .model = 0x3E, .midian_tick = 165 }, // Ivy Bridge-E
	{ .family = 0x06, .model = 0x3F, .midian_tick = 170 }, // Haswell-E
	{ .family = 0x06, .model = 0x45, .midian_tick = 160 }, // Haswell ULT
	{ .family = 0x06, .model = 0x46, .midian_tick = 160 }, // Haswell GT3e
	{ .family = 0x06, .model = 0x47, .midian_tick = 165 }, // Broadwell-H
	{ .family = 0x06, .model = 0x4E, .midian_tick = 170 }, // Skylake-U/Y
	{ .family = 0x06, .model = 0x4F, .midian_tick = 170 }, // Broadwell-EP/EX
	{ .family = 0x06, .model = 0x55, .midian_tick = 175 }, // Skylake-SP/X
	{ .family = 0x06, .model = 0x56, .midian_tick = 170 }, // Broadwell-DE
	{ .family = 0x06, .model = 0x5C, .midian_tick = 220 }, // Goldmont (Apollo Lake)
	{ .family = 0x06, .model = 0x5E, .midian_tick = 170 }, // Skylake-S/H
	{ .family = 0x06, .model = 0x5F, .midian_tick = 220 }, // Denverton
	{ .family = 0x06, .model = 0x6A, .midian_tick = 190 }, // Ice Lake-SP
	{ .family = 0x06, .model = 0x6C, .midian_tick = 190 }, // Ice Lake-DE
	{ .family = 0x06, .model = 0x7A, .midian_tick = 220 }, // Goldmont Plus
	{ .family = 0x06, .model = 0x7D, .midian_tick = 185 }, // Ice Lake-U/Y
	{ .family = 0x06, .model = 0x8C, .midian_tick = 185 }, // Tiger Lake-U/Y
	{ .family = 0x06, .model = 0x8D, .midian_tick = 190 }, // Tiger Lake-H
	{ .family = 0x06, .model = 0x8E, .midian_tick = 175 }, // Kaby Lake-U/Y
	{ .family = 0x06, .model = 0x9E, .midian_tick = 175 }, // Kaby/Coffee Lake-S
	{ .family = 0x06, .model = 0x97, .midian_tick = 200 }, // Alder Lake-S
	{ .family = 0x06, .model = 0x9A, .midian_tick = 195 }, // Alder Lake-P
	{ .family = 0x06, .model = 0xA5, .midian_tick = 180 }, // Comet Lake-S
	{ .family = 0x06, .model = 0xA6, .midian_tick = 180 }, // Comet Lake-U
	{ .family = 0x06, .model = 0xA7, .midian_tick = 190 }, // Rocket Lake-S
	{ .family = 0x06, .model = 0xB7, .midian_tick = 205 }, // Raptor Lake-S
	{ .family = 0x06, .model = 0xBA, .midian_tick = 200 }, // Raptor Lake-P
	{ .family = 0x06, .model = 0xAA, .midian_tick = 210 }, // Meteor Lake
	// --- AMD family 0x10 (K10) ---
	{ .family = 0x10, .model = 0x02, .midian_tick = 150 }, // Agena
	{ .family = 0x10, .model = 0x04, .midian_tick = 150 }, // Deneb
	{ .family = 0x10, .model = 0x06, .midian_tick = 155 }, // Regor
	{ .family = 0x10, .model = 0x0A, .midian_tick = 160 }, // Thuban
	// --- AMD family 0x12 (Llano) ---
	{ .family = 0x12, .model = 0x00, .midian_tick = 165 },
	{ .family = 0x12, .model = 0x01, .midian_tick = 165 },
	// --- AMD family 0x14 (Bobcat) ---
	{ .family = 0x14, .model = 0x00, .midian_tick = 220 },
	{ .family = 0x14, .model = 0x01, .midian_tick = 220 },
	{ .family = 0x14, .model = 0x02, .midian_tick = 225 },
	// --- AMD family 0x15 (Bulldozer/Piledriver/Steamroller/Excavator) ---
	{ .family = 0x15, .model = 0x00, .midian_tick = 200 }, // Bulldozer
	{ .family = 0x15, .model = 0x01, .midian_tick = 200 }, // Piledriver
	{ .family = 0x15, .model = 0x02, .midian_tick = 205 }, // Trinity/Richland
	{ .family = 0x15, .model = 0x10, .midian_tick = 200 }, // Kaveri
	{ .family = 0x15, .model = 0x13, .midian_tick = 205 }, // Godavari
	{ .family = 0x15, .model = 0x18, .midian_tick = 210 }, // Carrizo
	{ .family = 0x15, .model = 0x30, .midian_tick = 210 }, // Mullins
	{ .family = 0x15, .model = 0x38, .midian_tick = 215 }, // Excavator
	// --- AMD family 0x16 (Jaguar/Puma) ---
	{ .family = 0x16, .model = 0x00, .midian_tick = 225 }, // Jaguar
	{ .family = 0x16, .model = 0x30, .midian_tick = 230 }, // Puma
	// --- AMD family 0x17 (Zen/Zen+/Zen2) ---
	{ .family = 0x17, .model = 0x01, .midian_tick = 225 }, // Zen (Summit Ridge/Naples)
	{ .family = 0x17, .model = 0x08, .midian_tick = 225 }, // Zen (Threadripper)
	{ .family = 0x17, .model = 0x11, .midian_tick = 225 }, // Raven Ridge
	{ .family = 0x17, .model = 0x18, .midian_tick = 230 }, // Picasso
	{ .family = 0x17, .model = 0x20, .midian_tick = 228 }, // Dali (AMD 3015e mesure)
	{ .family = 0x17, .model = 0x30, .midian_tick = 230 }, // Dali/Renoir?
	{ .family = 0x17, .model = 0x31, .midian_tick = 230 }, // Rome
	{ .family = 0x17, .model = 0x60, .midian_tick = 235 }, // Renoir
	{ .family = 0x17, .model = 0x68, .midian_tick = 235 }, // Lucienne
	{ .family = 0x17, .model = 0x70, .midian_tick = 235 }, // Matisse?
	{ .family = 0x17, .model = 0x71, .midian_tick = 235 }, // Matisse
	{ .family = 0x17, .model = 0x90, .midian_tick = 235 }, // Van Gogh
	// --- AMD family 0x19 (Zen3/Zen4) ---
	{ .family = 0x19, .model = 0x00, .midian_tick = 245 }, // Milan?
	{ .family = 0x19, .model = 0x01, .midian_tick = 245 }, // Milan
	{ .family = 0x19, .model = 0x21, .midian_tick = 250 }, // Vermeer
	{ .family = 0x19, .model = 0x40, .midian_tick = 255 }, // Rembrandt
	{ .family = 0x19, .model = 0x44, .midian_tick = 255 }, // Rembrandt
	{ .family = 0x19, .model = 0x50, .midian_tick = 250 }, // Cezanne
	{ .family = 0x19, .model = 0x51, .midian_tick = 250 }, // Cezanne
	{ .family = 0x19, .model = 0x61, .midian_tick = 260 }, // Raphael
	{ .family = 0x19, .model = 0x70, .midian_tick = 265 }, // Phoenix
	{ .family = 0x19, .model = 0x74, .midian_tick = 265 }, // Phoenix
	{ .family = 0x19, .model = 0x75, .midian_tick = 265 }, // Hawk Point
	// --- AMD family 0x1A (Zen5) ---
	{ .family = 0x1A, .model = 0x00, .midian_tick = 280 },
	{ .family = 0x1A, .model = 0x02, .midian_tick = 280 },
	{ .family = 0x1A, .model = 0x24, .midian_tick = 285 },
	{ .family = 0x1A, .model = 0x44, .midian_tick = 285 },
};

/* Obtient la famille et le modele du CPU courant (decodage CPUID leaf 1). */
static void	getCPUFamilyModel(u32_t *family, u32_t *model)
{
	unsigned int	eax, ebx, ecx, edx;
	u32_t			base_family;
	u32_t			ext_family;
	u32_t			base_model;
	u32_t			ext_model;

	__cpuid(1, eax, ebx, ecx, edx);
	base_family = (eax >> 8) & 0xF;
	ext_family = (eax >> 20) & 0xFF;
	base_model = (eax >> 4) & 0xF;
	ext_model = (eax >> 16) & 0xF;

	*family = (base_family == 0xF) ? base_family + ext_family : base_family;
	if (base_family == 0x6 || base_family == 0xF)
		*model = base_model | (ext_model << 4);
	else
		*model = base_model;
}

/*
 * @name   getCPUReference
 * @brief  Look at the reference table and check if we found or family of processor on it
 * @return A pointer to the correcponding cpu reference or NULL if we dont found
 */
const struct s_cpu_reference	*getCPUReference(void)
{
	u32_t	family;
	u32_t	model;
	size_t	i;

	getCPUFamilyModel(&family, &model);
	i = 0;
	while (i < sizeof(g_cpu_reference) / sizeof(g_cpu_reference[0]))
	{
		if (g_cpu_reference[i].family == family
			&& g_cpu_reference[i].model == model)
			return (&g_cpu_reference[i]);
		i++;
	}
	return (NULL);
}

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
#include <stdio.h>
static bool	interpreteCPULatency(struct s_latency_stats *st)
{
	const struct s_cpu_reference *ref = getCPUReference();
	if (!ref)
		return (false);

	st->median = st->sample[SAMPLE_NUMBER / 2];;
	double ratio = st->median / 420;

	return (ratio >= 1);
}

bool calculateCPULatency(void)
{
	cpu_set_t				original_state;
	struct s_latency_stats	stat = { 0 };

	if (!initCPULatencyCalculation(&original_state))
		return (false);

	// Cold start
	for (u8_t i = 0 ; i < 10 ; i++)
		getSampleCPULatency();
	// Take the actual mesurement
	for (u8_t i = 0 ; i < SAMPLE_NUMBER ; i++)
		stat.sample[i] = getSampleCPULatency();

	// Reset the CPU affinity to the old state
	if (sched_setaffinity(0, sizeof(original_state), &original_state) != 0)
		return (false);

	// Sort the samples ascending
	sortSample(stat.sample);
	return (interpreteCPULatency(&stat));
}

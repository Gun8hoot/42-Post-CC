
/*
 * @name  cpu.h
 * @brief This file is the header file
 */
#pragma once

#define _GNU_SOURCE
#include "includes/types.h"
#include <cpuid.h>
#include <sched.h>
#include <stdbool.h>
#define REFERENCE_CPUID_MEDIAN_TICKS 150ULL

struct s_latency_stats
{
	u64_t	p10;	// Pessimistics | Worst case
	u64_t	p50;	// Median       | Base case
	u64_t	p90;	// Optimistic   | Best case
	bool	valid;	// Flag who say that the struct have "valid" value
};

enum e_latency
{
	latency_uninterpretable,
	latency_normal,
	latency_suspect,
	latency_likely_vm
};

bool	checkCPUVendor(void);
bool	calculateCPULatency(void);

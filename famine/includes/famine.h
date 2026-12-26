
#pragma once

// --- INCLUDE ---

#include <dirent.h>
#include <stddef.h>
#include <unistd.h>
#include <linux/elf.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

// --- DEFINE ---

#define TEMP1_PATH "/tmp/test"
#define TEMP2_PATH "/tmp/test2"
#define SIGNATURE "Famine version 1.0 (c)oded by sbonneau-nclavel"

bool	isVm(void);

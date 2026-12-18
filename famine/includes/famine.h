
#pragma once

// --- INCLUDE ---

#include <dirent.h>
#include <unistd.h>
#include <linux/elf.h>
#include "includes/lib.h"

// --- DEFINE ---

#define TEMP1_PATH "/tmp/test"
#define TEMP2_PATH "/tmp/test2"
#define MAX_RECURSION 256
#define SIGNATURE "Famine version 1.0 (c)oded by sbonneau-nclavel"

// --- ENUM ---

typedef enum e_entry_type
{
	ENTRY_ERROR = 0,
	ENTRY_INVALID,
	ENTRY_REGULAR,
	ENTRY_DIR
} t_entry_type;

typedef enum e_crawling_status
{
	CRAWLER_ERROR = 0,
	CRAWLER_CONTINUE,
	CRAWLER_STOP
} t_crawling_status;

typedef enum e_file_type
{
	FILE_UNKNOWN = 0,
	FILE_ELF32,
	FILE_ELF64,
	FILE_PDF
} t_file_type;

// --- STRUCT ---

typedef struct s_elf64
{
	Elf64_Ehdr	header;
	Elf64_Shdr	string_header;
} t_elf64;

typedef struct s_file_info32
{
	Elf32_Ehdr	header;
	Elf32_Shdr	string_header;

} t_file_info32;

// --- PROTOTYPE ---

t_crawling_status	crawl(char *current_location, size_t iteration);
void				infect(const char *str);

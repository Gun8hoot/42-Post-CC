
#pragma once

// --- INCLUDE ---

#include <dirent.h>
#include <stddef.h>
#include <unistd.h>
#include <linux/elf.h>
#include <inttypes.h>
#include <stdbool.h>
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

typedef struct s_ll
{

	void		*data;
	struct s_ll	*next;

} t_ll;

typedef struct s_elf64
{
	size_t		name_idx;
	Elf64_Ehdr	header;
	t_ll		*section_header;
	t_ll		*program_header;
	size_t		*filesize;

} t_elf64;

typedef struct s_elf32
{
	;
} t_elf32;

typedef struct s_file
{
	size_t		filesize;
	t_file_type	type;
	FILE		*stream;

	void		*info;
} t_file;

// --- TYPES ---
typedef uint8_t u8_t;
typedef uint16_t u16_t;
typedef uint32_t u32_t;
typedef uint64_t u64_t;

// --- PROTOTYPE ---

t_crawling_status	crawl(char *current_location, size_t iteration);
void				infect(const char *str);
void				infectElf64(FILE *stream, t_file *file);

void	destroyList(t_ll **list);
t_ll	*createNode(void *data);
t_ll	*createEmptyNode(void);
t_ll	*appendNodeBegin(t_ll **head, t_ll *node);
t_ll	*appendNodeEnd(t_ll **head, t_ll *node);



void	*readHeaderTable(FILE *stream, const size_t struct_size, const size_t number_of_entry, const size_t starting_offset);
void	*readHeaderTableEntry(t_ll **header_lst, FILE *stream, const size_t struct_size);

size_t	calculate_align(size_t number, size_t align_to);
u64_t	calculate_vaddr(t_elf64 *info);
bool	addpadding(FILE *stream, size_t padd);

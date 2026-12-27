
#pragma once

#include "includes/types.h"

#include <unistd.h>
#include <linux/elf.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct s_ll t_ll;
typedef struct s_file t_file;

typedef struct s_elf64
{
	size_t		name_idx;
	Elf64_Ehdr	header;
	t_ll		*section_header;
	t_ll		*program_header;
	size_t		*filesize;

} t_elf64;

void	*readHeaderTableEntry(t_ll **header_lst, FILE *stream, const size_t struct_size);
void	*readHeaderTable(FILE *stream, const size_t struct_size, const size_t number_of_entry, const size_t starting_offset);
size_t	calculate_align(size_t number, size_t align_to);
u64_t	calculate_vaddr(t_elf64 *info);
bool	addpadding(FILE *stream, size_t padd);
void	*searchSegmentByType(t_ll *head, Elf64_Word searching_type);
size_t	appendToshstr(FILE *stream, const char *name_to_add, t_elf64 **info);
size_t	rewriteshtab(FILE *stream, t_elf64 **info);
void	infectElf64(FILE *stream, t_file *file);
bool	checkInfectionElf(FILE *stream, t_elf64 **info);
bool	writePayload(FILE *stream, t_elf64 **info);

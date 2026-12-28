
#pragma once

#include "includes/files/file.h"
#include "includes/types.h"

#include <unistd.h>
#include <linux/elf.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct s_ll t_ll;
typedef struct s_file t_file;

typedef struct s_elf_ehdr
{
	u8_t	e_ident[EI_NIDENT];
	u16_t	e_type;
	u16_t	e_machine;
	u32_t	e_version;
	u64_t	e_entry;
	u64_t	e_phoff;
	u64_t	e_shoff;
	u32_t	e_flags;
	u16_t	e_ehsize;
	u16_t	e_phentsize;
	u16_t	e_phnum;
	u16_t	e_shentsize;
	u16_t	e_shnum;
	u16_t	e_shstrndx;
} t_elf_ehdr;

typedef struct s_elf_phdr
{
	u32_t	p_type;
	u32_t	p_flags;
	u64_t	p_offset;
	u64_t	p_vaddr;
	u64_t	p_paddr;
	u64_t	p_filesz;
	u64_t	p_memsz;
	u64_t	p_align;
} t_elf_phdr;

typedef struct s_elf_shdr
{
	u32_t	sh_name;
	u32_t	sh_type;
	u64_t	sh_flags;
	u64_t	sh_addr;
	u64_t	sh_offset;
	u64_t	sh_size;
	u32_t	sh_link;
	u32_t	sh_info;
	u64_t	sh_addralign;
	u64_t	sh_entsize;
} t_elf_shdr;

typedef union u_elf_header_raw
{
	Elf32_Ehdr	e32;
	Elf64_Ehdr	e64;
} t_elf_header_raw;

typedef struct s_elf
{
	size_t		name_idx;
	t_elf_ehdr	header;
	t_ll		*section_header;
	t_ll		*program_header;
	size_t		*filesize;
	u8_t		bits;
} t_elf;

size_t		elfHeaderSize(u8_t bits);
size_t		elfProgramHeaderSize(u8_t bits);
size_t		elfSectionHeaderSize(u8_t bits);
bool		readElfHeader(const void *raw, u8_t bits, t_elf_ehdr *out);
bool		writeElfHeader(const t_elf_ehdr *header, u8_t bits, void *raw);
t_elf_phdr	readProgramHeader(const void *raw, u8_t bits);
bool		writeProgramHeader(void *raw, u8_t bits, const t_elf_phdr *phdr);
t_elf_shdr	readSectionHeader(const void *raw, u8_t bits);
bool		writeSectionHeader(void *raw, u8_t bits, const t_elf_shdr *shdr);
void		*readHeaderTableEntry(t_ll **header_lst, FILE *stream, const size_t struct_size);
void		*readHeaderTable(FILE *stream, const size_t struct_size, const size_t number_of_entry, const size_t starting_offset);
size_t		calculate_align(size_t number, size_t align_to);
u64_t		calculate_vaddr(t_elf *info);
bool		addpadding(FILE *stream, size_t padd);
void		*searchSegmentByType(t_ll *head, u32_t searching_type, u8_t bits);
size_t		appendToshstr(FILE *stream, const char *name_to_add, t_elf **info);
size_t		rewriteshtab(FILE *stream, t_elf **info);
void		infectElf(FILE *stream, t_file *file);
bool		checkInfectionElf(FILE *stream, t_elf **info);
bool		writePayload(FILE *stream, t_elf **info);

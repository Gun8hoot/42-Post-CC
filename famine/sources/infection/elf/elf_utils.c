
#include "includes/elf.h"
#include "includes/linked_list.h"
#include "includes/logger.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

size_t	elfHeaderSize(u8_t bits)
{
	if (bits == 32)
		return (sizeof(Elf32_Ehdr));
	if (bits == 64)
		return (sizeof(Elf64_Ehdr));
	return (0);
}

size_t	elfProgramHeaderSize(u8_t bits)
{
	if (bits == 32)
		return (sizeof(Elf32_Phdr));
	if (bits == 64)
		return (sizeof(Elf64_Phdr));
	return (0);
}

size_t	elfSectionHeaderSize(u8_t bits)
{
	if (bits == 32)
		return (sizeof(Elf32_Shdr));
	if (bits == 64)
		return (sizeof(Elf64_Shdr));
	return (0);
}

/*
 * @name   readElfHeader
 * @brief  Convert a raw Elf32_Ehdr or Elf64_Ehdr into the class agnostic
 *         t_elf_ehdr structure
 * @return true if the header was read, false on invalid argument
 */
bool	readElfHeader(const void *raw, u8_t bits, t_elf_ehdr *out)
{
	if (!raw || !out)
		return (false);
	if (bits == 32)
	{
		const Elf32_Ehdr	*hdr = raw;

		memcpy(out->e_ident, hdr->e_ident, EI_NIDENT);
		out->e_type = hdr->e_type;
		out->e_machine = hdr->e_machine;
		out->e_version = hdr->e_version;
		out->e_entry = hdr->e_entry;
		out->e_phoff = hdr->e_phoff;
		out->e_shoff = hdr->e_shoff;
		out->e_flags = hdr->e_flags;
		out->e_ehsize = hdr->e_ehsize;
		out->e_phentsize = hdr->e_phentsize;
		out->e_phnum = hdr->e_phnum;
		out->e_shentsize = hdr->e_shentsize;
		out->e_shnum = hdr->e_shnum;
		out->e_shstrndx = hdr->e_shstrndx;
		return (true);
	}
	if (bits == 64)
	{
		const Elf64_Ehdr	*hdr = raw;

		memcpy(out->e_ident, hdr->e_ident, EI_NIDENT);
		out->e_type = hdr->e_type;
		out->e_machine = hdr->e_machine;
		out->e_version = hdr->e_version;
		out->e_entry = hdr->e_entry;
		out->e_phoff = hdr->e_phoff;
		out->e_shoff = hdr->e_shoff;
		out->e_flags = hdr->e_flags;
		out->e_ehsize = hdr->e_ehsize;
		out->e_phentsize = hdr->e_phentsize;
		out->e_phnum = hdr->e_phnum;
		out->e_shentsize = hdr->e_shentsize;
		out->e_shnum = hdr->e_shnum;
		out->e_shstrndx = hdr->e_shstrndx;
		return (true);
	}
	return (false);
}

/*
 * @name   writeElfHeader
 * @brief  Serialize a t_elf_ehdr into a raw Elf32_Ehdr or Elf64_Ehdr
 * @return true if the header was written, false if a value cannot fit in the
 *         target ELF class or on invalid argument
 */
bool	writeElfHeader(const t_elf_ehdr *header, u8_t bits, void *raw)
{
	if (!header || !raw)
		return (false);
	if (bits == 32)
	{
		Elf32_Ehdr	*hdr = raw;

		if (header->e_entry > UINT32_MAX || header->e_phoff > UINT32_MAX
			|| header->e_shoff > UINT32_MAX)
			return (false);
		memcpy(hdr->e_ident, header->e_ident, EI_NIDENT);
		hdr->e_type = header->e_type;
		hdr->e_machine = header->e_machine;
		hdr->e_version = header->e_version;
		hdr->e_entry = (Elf32_Addr)header->e_entry;
		hdr->e_phoff = (Elf32_Off)header->e_phoff;
		hdr->e_shoff = (Elf32_Off)header->e_shoff;
		hdr->e_flags = header->e_flags;
		hdr->e_ehsize = header->e_ehsize;
		hdr->e_phentsize = header->e_phentsize;
		hdr->e_phnum = header->e_phnum;
		hdr->e_shentsize = header->e_shentsize;
		hdr->e_shnum = header->e_shnum;
		hdr->e_shstrndx = header->e_shstrndx;
		return (true);
	}
	if (bits == 64)
	{
		Elf64_Ehdr	*hdr = raw;

		memcpy(hdr->e_ident, header->e_ident, EI_NIDENT);
		hdr->e_type = header->e_type;
		hdr->e_machine = header->e_machine;
		hdr->e_version = header->e_version;
		hdr->e_entry = header->e_entry;
		hdr->e_phoff = header->e_phoff;
		hdr->e_shoff = header->e_shoff;
		hdr->e_flags = header->e_flags;
		hdr->e_ehsize = header->e_ehsize;
		hdr->e_phentsize = header->e_phentsize;
		hdr->e_phnum = header->e_phnum;
		hdr->e_shentsize = header->e_shentsize;
		hdr->e_shnum = header->e_shnum;
		hdr->e_shstrndx = header->e_shstrndx;
		return (true);
	}
	return (false);
}

/*
 * @name   readProgramHeader
 * @brief  Convert a raw Elf32_Phdr or Elf64_Phdr into t_elf_phdr
 */
t_elf_phdr	readProgramHeader(const void *raw, u8_t bits)
{
	t_elf_phdr	ph = { 0 };

	if (!raw)
		return (ph);
	if (bits == 32)
	{
		const Elf32_Phdr	*src = raw;

		ph.p_type = src->p_type;
		ph.p_offset = src->p_offset;
		ph.p_vaddr = src->p_vaddr;
		ph.p_paddr = src->p_paddr;
		ph.p_filesz = src->p_filesz;
		ph.p_memsz = src->p_memsz;
		ph.p_flags = src->p_flags;
		ph.p_align = src->p_align;
	}
	else if (bits == 64)
	{
		const Elf64_Phdr	*src = raw;

		ph.p_type = src->p_type;
		ph.p_flags = src->p_flags;
		ph.p_offset = src->p_offset;
		ph.p_vaddr = src->p_vaddr;
		ph.p_paddr = src->p_paddr;
		ph.p_filesz = src->p_filesz;
		ph.p_memsz = src->p_memsz;
		ph.p_align = src->p_align;
	}
	return (ph);
}

/*
 * @name   writeProgramHeader
 * @brief  Serialize a t_elf_phdr into a raw Elf32_Phdr or Elf64_Phdr
 * @return true if the header was written, false if a value cannot fit in the
 *         target ELF class or on invalid argument
 */
bool	writeProgramHeader(void *raw, u8_t bits, const t_elf_phdr *ph)
{
	if (!raw || !ph)
		return (false);
	if (bits == 32)
	{
		Elf32_Phdr	*dst = raw;

		if (ph->p_offset > UINT32_MAX || ph->p_vaddr > UINT32_MAX
			|| ph->p_paddr > UINT32_MAX || ph->p_filesz > UINT32_MAX
			|| ph->p_memsz > UINT32_MAX || ph->p_align > UINT32_MAX)
			return (false);
		dst->p_type = ph->p_type;
		dst->p_offset = (Elf32_Off)ph->p_offset;
		dst->p_vaddr = (Elf32_Addr)ph->p_vaddr;
		dst->p_paddr = (Elf32_Addr)ph->p_paddr;
		dst->p_filesz = (Elf32_Word)ph->p_filesz;
		dst->p_memsz = (Elf32_Word)ph->p_memsz;
		dst->p_flags = ph->p_flags;
		dst->p_align = (Elf32_Word)ph->p_align;
		return (true);
	}
	if (bits == 64)
	{
		Elf64_Phdr	*dst = raw;

		dst->p_type = ph->p_type;
		dst->p_flags = ph->p_flags;
		dst->p_offset = ph->p_offset;
		dst->p_vaddr = ph->p_vaddr;
		dst->p_paddr = ph->p_paddr;
		dst->p_filesz = ph->p_filesz;
		dst->p_memsz = ph->p_memsz;
		dst->p_align = ph->p_align;
		return (true);
	}
	return (false);
}

/*
 * @name   readSectionHeader
 * @brief  Convert a raw Elf32_Shdr or Elf64_Shdr into t_elf_shdr
 */
t_elf_shdr	readSectionHeader(const void *raw, u8_t bits)
{
	t_elf_shdr	sh = { 0 };

	if (!raw)
		return (sh);
	if (bits == 32)
	{
		const Elf32_Shdr	*src = raw;

		sh.sh_name = src->sh_name;
		sh.sh_type = src->sh_type;
		sh.sh_flags = src->sh_flags;
		sh.sh_addr = src->sh_addr;
		sh.sh_offset = src->sh_offset;
		sh.sh_size = src->sh_size;
		sh.sh_link = src->sh_link;
		sh.sh_info = src->sh_info;
		sh.sh_addralign = src->sh_addralign;
		sh.sh_entsize = src->sh_entsize;
	}
	else if (bits == 64)
	{
		const Elf64_Shdr	*src = raw;

		sh.sh_name = src->sh_name;
		sh.sh_type = src->sh_type;
		sh.sh_flags = src->sh_flags;
		sh.sh_addr = src->sh_addr;
		sh.sh_offset = src->sh_offset;
		sh.sh_size = src->sh_size;
		sh.sh_link = src->sh_link;
		sh.sh_info = src->sh_info;
		sh.sh_addralign = src->sh_addralign;
		sh.sh_entsize = src->sh_entsize;
	}
	return (sh);
}

/*
 * @name   writeSectionHeader
 * @brief  Serialize a t_elf_shdr into a raw Elf32_Shdr or Elf64_Shdr
 * @return true if the header was written, false if a value cannot fit in the
 *         target ELF class or on invalid argument
 */
bool	writeSectionHeader(void *raw, u8_t bits, const t_elf_shdr *sh)
{
	if (!raw || !sh)
		return (false);
	if (bits == 32)
	{
		Elf32_Shdr	*dst = raw;

		if (sh->sh_flags > UINT32_MAX || sh->sh_addr > UINT32_MAX
			|| sh->sh_offset > UINT32_MAX || sh->sh_size > UINT32_MAX
			|| sh->sh_addralign > UINT32_MAX || sh->sh_entsize > UINT32_MAX)
			return (false);
		dst->sh_name = sh->sh_name;
		dst->sh_type = sh->sh_type;
		dst->sh_flags = (Elf32_Word)sh->sh_flags;
		dst->sh_addr = (Elf32_Addr)sh->sh_addr;
		dst->sh_offset = (Elf32_Off)sh->sh_offset;
		dst->sh_size = (Elf32_Word)sh->sh_size;
		dst->sh_link = sh->sh_link;
		dst->sh_info = sh->sh_info;
		dst->sh_addralign = (Elf32_Word)sh->sh_addralign;
		dst->sh_entsize = (Elf32_Word)sh->sh_entsize;
		return (true);
	}
	if (bits == 64)
	{
		Elf64_Shdr	*dst = raw;

		dst->sh_name = sh->sh_name;
		dst->sh_type = sh->sh_type;
		dst->sh_flags = sh->sh_flags;
		dst->sh_addr = sh->sh_addr;
		dst->sh_offset = sh->sh_offset;
		dst->sh_size = sh->sh_size;
		dst->sh_link = sh->sh_link;
		dst->sh_info = sh->sh_info;
		dst->sh_addralign = sh->sh_addralign;
		dst->sh_entsize = sh->sh_entsize;
		return (true);
	}
	return (false);
}

/*
 * @name   readHeaderTable
 * @brief  This function will read a ELF Header Table and place the content of
 *         that table on a linked list of type t_ll. The caller function must
 *         place the stream cursor at the right place before hoping on that function
 * @param  header_lst a pointer to pointer to the head of the linked list where the
 *         entry will be stored
 * @param  stream the file where read the data
 * @param  struct_size the size of the structure where the readed data will be putted
 * @return It can return NULL if a read/allocation failed or the pointer to the head
 *         of the list
 */
void	*readHeaderTableEntry(t_ll **header_lst, FILE *stream, const size_t struct_size)
{
	t_ll	*new_node = createEmptyNode();
	size_t	readed;

	if (!new_node)
	{
		writeLog(craftLog("Failed to allocate memory for a new node"), LOG_ERROR);
		return (NULL);
	}
	new_node->data = malloc(struct_size);
	if (!new_node->data)
	{
		writeLog(craftLog("Failed to allocate memory for a new node data"), LOG_ERROR);
		free(new_node);
		return (NULL);
	}
	readed = fread(new_node->data, sizeof(char), struct_size, stream);
	if (readed != struct_size || ferror(stream))
	{
		writeLog(craftLog("Failed to read the content of a header table"), LOG_ERROR);
		free(new_node->data);
		free(new_node);
		return (NULL);
	}
	appendNodeEnd(header_lst, new_node);
	return (*header_lst);
}

/*
 * @name   readHeaderTable
 * @brief  Wrapper for the readHeaderTableEntry function who getther every
 *         entry on a header table and put everything a linked list
 * @param  stream the stream itself who is the ELF binary to patch
 * @param  struct_size the size of the structure where the data will be stored
 * @param  number_of_entry the number of entry available on the table
 * @param  starting_offset the location on the file of the header table
 * @return NULL if something goes wrong or the well formed linked list with
 *         every data on it
 */
void	*readHeaderTable(FILE *stream, const size_t struct_size, const size_t number_of_entry, const size_t starting_offset)
{
	t_ll	*head = NULL;

	if (!stream || struct_size == 0 || number_of_entry == 0)
		return (NULL);
	if (fseek(stream, (long)starting_offset, SEEK_SET) != 0)
		return (NULL);
	for (size_t i = 0; i < number_of_entry; i++)
	{
		if (!readHeaderTableEntry(&head, stream, struct_size))
		{
			destroyList(&head);
			return (NULL);
		}
	}
	return (head);
}
/*
 * @name   calculate_align
 * @brief  This function calculate if needed the align
 * @param  number the number we want align
 * @param  align_to the number we want align or number
 * @return The alignement of our param "number"
 */
size_t	calculate_align(size_t number, size_t align_to)
{
	return ((number + align_to - 1) & ~(align_to - 1));
}
/*
 * @name   calculate_vaddr
 * @brief  This function allow us to calculate the virtual address of our segment to
 */
u64_t	calculate_vaddr(t_elf *info)
{
	u64_t	vaddr_max = 0;

	if (!info)
		return (0);
	// We iterate through every entry of the program header to find every PT_LOAD
	// type to calculate our section virtual address
	for (t_ll *node = info->program_header ; node ; node = node->next)
	{
		t_elf_phdr	ph = readProgramHeader(node->data, info->bits);

		if (ph.p_type == PT_LOAD)
		{
			u64_t	end = ph.p_vaddr + ph.p_memsz;

			if (end < ph.p_vaddr)
				continue ;
			if (end > vaddr_max)
				vaddr_max = end;
		}
	}
	return (calculate_align(vaddr_max, 0x1000));
}

/*
 * @name   addPadding
 * @brief  Add zeros between the start location and the end location
 * @param  stream the stream to write the padding
 * @param  padd how many zeros should we write on the file
 * @return true if the padding where well added, false if not
 * @note   The caller should seek to the right place where to write the padding
 *         before entring the function.
 */
bool	addpadding(FILE *stream, size_t padd)
{
	while (padd > 0)
	{
		if (fputc('\0', stream) == EOF)
			return (false);
		padd--;
	}
	return (true);
}

/*
 * @name   searchSegmentByType
 * @brief  This function will search on the linked list t_ll
 * @return It return the first raw Elf32_Phdr/Elf64_Phdr with the first segment
 *         with the type that we have searched
 */
void	*searchSegmentByType(t_ll *head, u32_t searching_type, u8_t bits)
{
	for (t_ll *node = head ; node ; node = node->next)
	{
		t_elf_phdr	ph = readProgramHeader(node->data, bits);

		if (ph.p_type == searching_type)
			return (node->data);
	}
	return (NULL);
}

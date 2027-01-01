
#include "includes/elf.h"
#include "includes/linked_list.h"
#include "includes/logger.h"
#include <stdint.h>
#include <stdlib.h>

/*
 * @detail This variable is an array who contain the opcode of our shellcode that
 *         will be injected on our custom section in the binary. At the moment
 *         where i write those line, ive didnt write the payload yet (that why ive only
 *         put \x00 on it)
 */
const u8_t	payload[] = {
	'\x00', '\x00', '\x00'
};
size_t payload_len = sizeof(payload) / sizeof(payload[0]);

/*
 * @name   replacePtNote
 * @brief  To let know that our new section exist, we must add our section
 *         entry to the ELF program header. We can theoriclly add it manually
 *         but that hard asf because if you add your new entry, you will move
 *         EVERY offset to every section/segment. So to avoid needing to recalculate
 *         eveery offset ive chose to hijack a PT_NOTE entry on the program header.
 *         The content of the segment (where the injected code lives) is
 *         appended after the copied .shstrtab and before the new section header table.
 * @param  stream the stream where to write our entry on the program header
 * @param  info the struct who carry every information about the ELF file
 * @param  new_segment the struct who carry every information about the new
 *         segment like is virtual address, his size and more
 * @return The index of the segment on the program header table or -1 in case of error
 */
static int	replacePtNote(FILE *stream, t_elf **info, const t_elf_phdr *new_segment)
{
	int			index = 0;
	long		saved_pos;
	size_t		phdr_size;

	if (!stream || !*info || !(*info)->program_header || !new_segment)
		return (-1);
	phdr_size = elfProgramHeaderSize((*info)->bits);
	if (phdr_size == 0)
		return (-1);
	saved_pos = ftell(stream);
	if (saved_pos < 0)
		return (-1);
	for (t_ll *node = (*info)->program_header ; node ; node = node->next)
	{
		t_elf_phdr	ph = readProgramHeader(node->data, (*info)->bits);

		if (ph.p_type == PT_NOTE)
		{
			if (!writeProgramHeader(node->data, (*info)->bits, new_segment))
				return (-1);
			if (fseek(stream, (long)((*info)->header.e_phoff
					+ (u64_t)index * (*info)->header.e_phentsize), SEEK_SET) != 0)
				return (-1);
			if (fwrite(node->data, sizeof(char), phdr_size, stream) != phdr_size
				|| ferror(stream))
				return (-1);
			if (fseek(stream, saved_pos, SEEK_SET) != 0)
				return (-1);
			return (index);
		}
		index++;
	}
	writeLog(craftLog("Cannot find a PT_NOTE segment on the program header"), LOG_ERROR);
	return (-1);
}

/*
 * @name   writePayload
 * @brief  This function is charged to added the new section on the file
 * @param  stream the stream where the file is
 * @param  info the struct where every info of the ELF are stored
 * @return True if the new segment have been create on the file, false if it not
 */
bool	writePayload(FILE *stream, t_elf **info)
{
	t_elf_phdr	new_segment = { 0 };
	t_elf_shdr	shdr = { 0 };
	t_ll		*node = NULL;
	union
	{
		Elf32_Phdr	p32;
		Elf64_Phdr	p64;
	}			raw_phdr;
	long		current;
	size_t		padding;
	int			ph_index;
	bool		success = false;

	if (!stream || !*info || !(*info)->filesize || !(*info)->program_header)
		return (false);

	// Initialize our segment
	new_segment.p_type = PT_LOAD;
	new_segment.p_flags = PF_R | PF_X;
	new_segment.p_offset = calculate_align(*(*info)->filesize, 0x1000);
	new_segment.p_vaddr = calculate_vaddr(*info);
	new_segment.p_paddr = new_segment.p_vaddr;
	new_segment.p_filesz = payload_len;
	new_segment.p_memsz = payload_len;
	new_segment.p_align = 0x1000;

	// Ensure the new segment can be represented for this ELF class
	if (!writeProgramHeader(&raw_phdr, (*info)->bits, &new_segment))
		return (false);

	// Creating our new section header entry
	node = createEmptyNode();
	if (!node)
		return (false);
	node->data = calloc(1, elfSectionHeaderSize((*info)->bits));
	if (!node->data)
		goto epilogue;

	// Setting data in our entry
	shdr.sh_name = (u32_t)(*info)->name_idx;
	shdr.sh_type = SHT_PROGBITS;
	shdr.sh_flags = SHF_ALLOC | SHF_EXECINSTR;
	shdr.sh_offset = new_segment.p_offset;
	shdr.sh_size = new_segment.p_filesz;
	shdr.sh_addr = new_segment.p_vaddr;
	shdr.sh_addralign = 0x10;
	if (!writeSectionHeader(node->data, (*info)->bits, &shdr))
		goto epilogue;

	if (fseek(stream, 0, SEEK_END) != 0)
		goto epilogue;
	current = ftell(stream);
	if (current < 0 || (u64_t)current > new_segment.p_offset)
		goto epilogue;
	padding = (size_t)(new_segment.p_offset - (u64_t)current);
	if (!addpadding(stream, padding))
		goto epilogue;
	if (fwrite(payload, sizeof(char), payload_len, stream) != payload_len
		|| ferror(stream))
		goto epilogue;

	current = ftell(stream);
	if (current < 0)
		goto epilogue;
	*(*info)->filesize = (size_t)current;
	ph_index = replacePtNote(stream, info, &new_segment);
	if (ph_index < 0)
		goto epilogue;
	if ((*info)->header.e_shnum == UINT16_MAX)
		goto epilogue;
	appendNodeEnd(&(*info)->section_header, node);
	(*info)->header.e_shnum += 1;
	success = true;

	epilogue:
	if (!success)
	{
		free(node->data);
		free(node);
	}
	return (success);
}

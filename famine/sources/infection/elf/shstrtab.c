
#include "includes/elf.h"
#include "includes/lib.h"
#include "includes/linked_list.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/*
 * @name   rewriteshtab
 * @brief  This function will rewrite the section header table at the end of
 *         the file. The information of the new table is stored on a linked list
 *         of type t_ll
 * @param  stream the stream where the data should be stored
 * @param  info the t_elf every information of the file is stored
 * @return The number of bytes written on succes or 0 if an error happen
 * @todo   Split into multiple function, it's actually ugly asf
 */
size_t	rewriteshtab(FILE *stream, t_elf **info)
{
	size_t		written = 0;
	size_t		entry_size;
	size_t		sht_off;
	long		pos;
	t_ll		*ptr;

	if (!stream || !*info || !(*info)->section_header)
		return (0);
	entry_size = elfSectionHeaderSize((*info)->bits);
	if (entry_size == 0)
		return (0);
	if (fseek(stream, 0, SEEK_END) != 0)
		return (0);
	pos = ftell(stream);
	if (pos < 0)
		return (0);
	sht_off = calculate_align((size_t)pos, (*info)->bits == 32 ? 4 : 8);
	if ((*info)->bits == 32 && sht_off > UINT32_MAX)
		return (0);
	if (!addpadding(stream, sht_off - (size_t)pos))
		return (0);
	(*info)->header.e_shoff = sht_off;
	ptr = (*info)->section_header;
	while (ptr)
	{
		size_t	n = fwrite(ptr->data, sizeof(char), entry_size, stream);

		if (n != entry_size || ferror(stream))
			return (0);
		written += n;
		ptr = ptr->next;
	}
	if ((*info)->filesize)
	{
		pos = ftell(stream);
		if (pos >= 0)
			*(*info)->filesize = (size_t)pos;
	}
	return (written);
}

/*
 * @name   appendToshstr
 * @brief  This function append at the end of the .shstrtab the given string
 *         on name_to_add
 * @param  stream the stream where the data should be stored
 * @param  name_to_add the string to add at the end of the .shstrtab
 * @param  info the t_elf every information of the file is stored
 * @return The number of bytes written on succes or 0 if an error happen
 * @todo   ned to clean, its ugly asf
 */
size_t	appendToshstr(FILE *stream, const char *name_to_add, t_elf **info)
{
	size_t			add_len;
	size_t			old_size;
	size_t			new_off;
	size_t			readed;
	long			pos;
	unsigned char	*buf;
	t_ll			*ptr;
	t_elf_shdr		shstr;

	if (!stream || !name_to_add || !info || !*info || !(*info)->filesize)
		return (0);

	// Go to the .shstrtab entry on the section header table
	ptr = (*info)->section_header;
	for (u32_t i = 0 ; i != (*info)->header.e_shstrndx ; i++)
	{
		if (!ptr)
			return (0);
		ptr = ptr->next;
	}
	if (!ptr || !ptr->data)
		return (0);

	shstr = readSectionHeader(ptr->data, (*info)->bits);
	add_len = fn_strlen(name_to_add) + 1;
	old_size = (size_t)shstr.sh_size;
	if (old_size > SIZE_MAX - add_len)
		return (0);
	buf = malloc(old_size + add_len);
	if (!buf)
		return (0);

	if (fseek(stream, (long)shstr.sh_offset, SEEK_SET) != 0)
	{
		free(buf);
		return (0);
	}
	readed = fread(buf, sizeof(char), old_size, stream);
	if (readed != old_size || ferror(stream))
	{
		free(buf);
		return (0);
	}
	memcpy(buf + old_size, name_to_add, add_len);
	if (fseek(stream, 0, SEEK_END) != 0)
	{
		free(buf);
		return (0);
	}
	pos = ftell(stream);
	if (pos < 0)
	{
		free(buf);
		return (0);
	}
	new_off = (size_t)pos;
	if (fwrite(buf, sizeof(char), old_size + add_len, stream) != old_size + add_len
		|| ferror(stream))
	{
		free(buf);
		return (0);
	}
	(*info)->name_idx = (size_t)shstr.sh_size;
	shstr.sh_offset = new_off;
	shstr.sh_size = old_size + add_len;
	if (!writeSectionHeader(ptr->data, (*info)->bits, &shstr))
	{
		free(buf);
		return (0);
	}
	*(*info)->filesize = (size_t)ftell(stream);
	free(buf);
	return (add_len);
}

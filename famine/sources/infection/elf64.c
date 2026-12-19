
#include "includes/famine.h"
#include "includes/lib.h"

#include <linux/elf.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void	*readHeaderTable(t_ll **header_lst, FILE *stream, size_t struct_size)
{
	t_ll	*new_node = createEmptyNode();

	if (!new_node)
		return (NULL);
	new_node->data = malloc(struct_size);
	if (!new_node->data)
	{
		free(new_node);
		return (NULL);
	}
	fread(new_node->data, sizeof(char), struct_size, stream);
	if (ferror(stream))
	{
		free(new_node->data);
		free(new_node);
		return (NULL);
	}
	appendNodeEnd(header_lst, new_node);
	return(header_lst);
}

static bool	init_infection(FILE *stream, t_elf64 *info)
{
	bool	error = true;

	// Read the ELF header
	freadFromBeginning(stream, 0, sizeof(info->header), &info->header, &error);
	if (error)
		return (false);

	// Read the ELF section header
	fseek(stream, info->header.e_shoff, SEEK_SET);
	// Since sh_num is on 16 bits signed, the maximum number of section possible is 65279
	for (size_t fallback = 0 ; fallback != 0xFEFF ; fallback++)
	{
		if (!readHeaderTable(&info->section_header, stream, sizeof(Elf64_Shdr)))
			break;
	}

	return (true);
}

bool	infect_elf64(FILE *stream, t_file *file)
{
	bool	state = true;
	t_elf64	*st = file->info;

	if (!init_infection(stream, &file->info))
		goto epilogue;

	epilogue:
		if (file->info)

		return (state);
}

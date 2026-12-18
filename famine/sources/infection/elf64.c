
#include "includes/famine.h"
#include <linux/elf.h>
#include <stdbool.h>
#include <stdio.h>

static bool	init_infection(FILE *stream, t_elf64 *info)
{
	if (fread(&info->header, sizeof(char), sizeof(Elf64_Ehdr), stream) <= 0)
		return (false);
	if (fread(&info->string_header, sizeof(char), sizeof(Elf64_Shdr), stream) <= 0)
		return (false);
	return (true);
}



bool	infect_elf64(FILE *stream)
{
	t_elf64	info = {0};
	Elf64

	if (!init_infection(stream, &info))
		return (false);
	return (true);
}


#include "includes/famine.h"
#include <linux/elf.h>
#include <stdio.h>
#include <stdbool.h>

t_file_type	identify(FILE *stream)
{
	char		buff[8] = { 0 };

	if (!stream)
		return (FILE_UNKNOWN);
	// Read 8 bytes (contain most of header)
	if (fread(&buff, sizeof(char), 8, stream) < 0)
		return (FILE_UNKNOWN);
	// Return at the beginning of the file
	fseek(stream, 0, SEEK_SET);
	// Check if the magic number is an "\x0x7FELF" who indicate that the file is an ELF
	if (buff[0] == ELFMAG0 || buff[1] == ELFMAG1 ||buff[2] == ELFMAG2 ||buff[3] == ELFMAG3)
	{
		if (buff[4] == ELFCLASS32)
			return (FILE_ELF32);
		if (buff[4] == ELFCLASS64)
			return (FILE_ELF64);
	}
	return (FILE_UNKNOWN);
}

void	infect(const char *str)
{
	FILE 		*stream = NULL;
	t_file_type	type = FILE_UNKNOWN;

	if (!str)
		return;

	stream = fopen(str, "r+");
	if (!stream)
		return;

	type = identify(stream);
	if (type == FILE_ELF32)
		;
	else if (type == FILE_ELF64)
		;
}

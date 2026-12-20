
#include "includes/famine.h"
#include <linux/elf.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

static t_file_type	identify(FILE *stream)
{
	char		buff[8] = { 0 };

	if (!stream)
		return (FILE_UNKNOWN);
	// Read 8 bytes (contain most of header)
	if (fread(&buff, sizeof(char), 8, stream) == 0)
		return (FILE_UNKNOWN);
	// Return at the beginning of the file
	fseek(stream, 0, SEEK_SET);
	// Check if the magic number is an "\x0x7FELF" who indicate that the file is an ELF
	if (buff[0] == ELFMAG0 && buff[1] == ELFMAG1
		&& buff[2] == ELFMAG2 && buff[3] == ELFMAG3)
	{
		if (buff[4] == ELFCLASS32)
			return (FILE_ELF32);
		if (buff[4] == ELFCLASS64)
			return (FILE_ELF64);
	}
	return (FILE_UNKNOWN);
}

static bool	init_infect(const char *filepath, t_file *file)
{

	// Open the binary file
	file->stream = fopen(filepath, "r+");
	if (!file->stream)
	{
		fprintf(stderr, "Error: Failed to open the file %s\n", filepath);
		return (false);
	}

	// Go at the end of the file to get the total size and return at the begining
	fseek(file->stream, 0, SEEK_END);
	file->filesize = ftell(file->stream);
	fseek(file->stream, 0, SEEK_SET);

	// Identify the file type
	file->type = identify(file->stream);

	return (true);
}

void	infect(const char *filepath)
{
	t_file		file = { 0 };

	if (!init_infect(filepath, &file))
		return;
	switch (file.type) {
		case FILE_ELF32:
			printf("FILE_ELF32\n");
			break;
		case FILE_ELF64:
			printf("FILE_ELF64\n");
			file.info = calloc(1, sizeof(t_elf64));
			if (!file.info)
			{
				fprintf(stderr, "Error: Failed to allocated memory for t_elf64 struct\n");
				break;
			}
			// We will need it later for the injection
			(*(t_elf64 *)(file.info)).filesize = &file.filesize;
			infectElf64(file.stream, &file);
			break;
		default:
			printf("FILE_UNKNOWN\n");
			break;
	}
	if (file.info)
		free(file.info);
	if (file.stream)
		fclose(file.stream);
}

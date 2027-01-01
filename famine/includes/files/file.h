
#pragma once

#include <unistd.h>
#include <stdio.h>

typedef enum e_entry_type
{
	ENTRY_ERROR = 0,
	ENTRY_INVALID,
	ENTRY_REGULAR,
	ENTRY_DIR
} t_entry_type;

typedef enum e_file_type
{
	FILE_UNKNOWN = 0,
	FILE_ELF32,
	FILE_ELF64,
	FILE_PNG,
	FILE_PDF
} t_file_type;


typedef struct s_file
{
	size_t		filesize;
	t_file_type	type;
	FILE		*stream;
	const char	*filepath;

	void		*info;
} t_file;

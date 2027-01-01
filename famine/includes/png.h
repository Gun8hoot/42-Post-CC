
#pragma once

#include "includes/types.h"
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>

#define PNG_MAGIC "\x89\x50\x4E\x47\x0D\x0A\x1A\x0A"
#define PNG_SIGNATURE "Author\0" SIGNATURE
#define PNG_SIGNATURE_LEN (sizeof(PNG_SIGNATURE) - 1)

typedef struct s_file t_file;
typedef struct s_ll t_ll;

typedef struct s_text_data
{
	char	*keyword;
	char	*explain;
} t_text_data;

typedef struct s_chunk
{
	u32_t			length;	// The length of the data
	char			type[5];// The type of chunk
	ssize_t			offset;	// The offset of the chunk
	t_text_data	*text_data;	// If the chunk is a tEXt chunk, it will extract
	                        // the keyword and the reason of the chunk
	u32_t			crc;	// The CRC of the chunk
} t_chunk;

typedef struct s_png
{
	u8_t	header[8];
	t_ll	*chunk;		/* If the chunk is a tEXt chunk, this linked list store
							   in a key-value format every keyword already on the file */
} t_png;

void	infectPNG(t_file *file);
t_ll	*extractPNGChunk(FILE *stream, t_png *png);
bool	validPNGSignature(FILE *stream, const char *filepath);
u32_t	u32FromBigEldian(const u8_t data[4]);
u32_t	u32ToBigEldian(const u8_t data[4]);
u32_t	crc32Update(u32_t crc, const u8_t *data, size_t len);
u32_t	crc32Chunk(const u8_t type[4], const u8_t *data, size_t len);
bool	shrinkFile(FILE *stream, t_png *png);
bool	injectChunk(FILE *stream, t_png *png);

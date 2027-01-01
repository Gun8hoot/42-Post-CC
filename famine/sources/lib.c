
#include "includes/lib.h"
#include "includes/types.h"
#include <immintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * @name   fn_strcmp
 * @brief  Compare two string to check if it's the same content
 * @todo   Switch from scalar to packed
 */
uint8_t	fn_strcmp(const char *str1, const char *str2)
{
	for (
		size_t i = 0;
		str1[i] || str2[i];
		i++
		)
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
	}
	return (0);
}

/*
 * @name   fn_strlen
 * @brief  This function count the length of a string, but instead of using
 *         a regular one byte by one byte comparison we are using a 128 bits
 *         XMM register.
 * @detail XMM register are CPU register that can handle 128 bits in total.
 *         The main adventage of using SSE (the family cpu register/operation
 *         that add XMM) is that instead of doing bytes by bytes (scalar) operation,
 *         it will take pack 16 bytes and doing the operation in paralel. This
 *         methodes allow use to doing big optimization on our program.
 * @return It return the size of the string
 */
size_t	fn_strlen(const char *str)
{
	// Empty the XMM register
	const __m128i	zero = _mm_setzero_si128();
	// Save the pointer
	const char		*ptr = str;
	// Store the address of our string
	uintptr_t		address;
	// Our bitwise operation mask
	int				mask;
	// The number of bytes to skip
	size_t			offset;
	// The XMM register who store the result of the SSE operation
	__m128i			chunk;

	if (!str)
		return (0);

	address = (uintptr_t)ptr;
	offset = address & 15;
	// First load of chunk of our string
	chunk = _mm_load_si128((const __m128i *)(address & ~(uintptr_t)15));
	// Initialized our mask with the chunk get before
	mask = _mm_movemask_epi8(_mm_cmpeq_epi8(chunk, zero));
	// Remove the bytes to ignore from the mask
	mask &= ~((1 << offset) - 1);

	// if the chunk have a null terminator on it
	if (mask)
		// return the location of the terminator
		return ((size_t)__builtin_ctz(mask) - offset);
	// Move from 16 bytes on our string
	ptr += 16 - offset;
	while (1)
	{
		chunk = _mm_load_si128((const __m128i *)ptr);
		mask = _mm_movemask_epi8(_mm_cmpeq_epi8(chunk, zero));
		// If we found the terminator on the chunk
		if (mask)
			// Return the numer of bytes we have processed + the location of the terminator
			return ((size_t)(ptr - str) + (size_t)__builtin_ctz(mask));
		ptr += 16;
	}
}

size_t	freadFromBeginning(FILE *stream, size_t start_location, size_t n, void *location, bool *error)
{
	size_t	readed;

	fseek(stream, start_location, SEEK_SET);
	readed = fread(location, sizeof(char), n, stream);
	if (ferror(stream))
		*error = true;
	return (readed);
}

/*
 * @name   readLine
 * @brief  Mini equivalent of std::getline: read one line from stream into a
 *         dynamically allocated NUL-terminated string. The '\n' is consumed
 *         but not included in the result.
 * @param  stream the stream to read from
 * @return The allocated line, or NULL on EOF without data, read error or
 *         allocation failure. The caller must free the returned string.
 */
char	*fn_readLine(FILE *stream, char delim)
{
	size_t	capacity = 128;
	size_t	len = 0;
	char	*line;
	int		c;

	if (!stream)
		return (NULL);
	line = malloc(capacity);
	if (!line)
		return (NULL);
	while (1)
	{
		c = fgetc(stream);
		if (c == EOF)
		{
			if (ferror(stream) || len == 0)
			{
				free(line);
				return (NULL);
			}
			break ;
		}
		if (c == delim)
			break ;
		if (len + 1 >= capacity)
		{
			char	*new_line;

			if (capacity > SIZE_MAX / 2)
			{
				free(line);
				return (NULL);
			}
			new_line = realloc(line, capacity * 2);
			if (!new_line)
			{
				free(line);
				return (NULL);
			}
			line = new_line;
			capacity *= 2;
		}
		line[len++] = (char)c;
	}
	line[len] = '\0';
	return (line);
}

u32_t	fn_btol32(const u8_t buff[4])
{
	return ((buff[0] >> 24) | (buff[1] >> 16) | (buff[2] >> 8) | buff[3]);
}
u32_t	fn_ltob32(const u8_t buff[4])
{
	return ((buff[0] << 24) | (buff[1] << 16) | (buff[2] << 8) | buff[3]);
}

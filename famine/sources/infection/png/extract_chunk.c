
#include "includes/famine.h"
#include "includes/linked_list.h"
#include "includes/logger.h"
#include "includes/png.h"
#include "includes/types.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * @name   parseTEXTData
 * @brief  This function
 * @param  data The string who contain the reason and the methode of the tEXt
 *              chunk
 * @param  chunk_length The size of the content of tEXt chunk
 * @return In success it return a t_text_data struct with every information
 *         parsed. If it failed somewhere it return NULL
 */
static t_text_data	*parseTEXTData(const char *data, u32_t chunk_length)
{
	t_text_data	*text;
	const char	*ch;
	size_t		keyword_len;

	text = calloc(1, sizeof(t_text_data));
	if (!text)
	{
		writeLog("Failed to allocated memory for tEXt data", LOG_ERROR);
		return (NULL);
	}
	// Since the date is in "keyword\0explain...\0", we go search for the first
	// \0 to get the complete keyword, with that we can do pointer operation to get
	// the size of our word
	ch = strchr(data, '\0');
	keyword_len = ch == NULL ? (uintptr_t)data - 0 : (uintptr_t)ch - (uintptr_t)data;
	if (keyword_len == (uintptr_t)data)
	{
		writeLog("Malformed tEXt data", LOG_ERROR);
		return (NULL);
	}

	// Copy every information into the struct
	text->keyword = malloc(sizeof(char) * keyword_len + 1);
	text->explain = malloc(sizeof(char) * (chunk_length - keyword_len + 1));
	if (!text->keyword || !text->explain)
	{
		if (text->keyword)
			free(text->keyword);
		if (text->explain)
			free(text->explain);
		return (NULL);
	}
	strncpy(text->keyword, data, keyword_len);
	strncpy(text->explain, &data[keyword_len + 1], chunk_length - keyword_len);
	return (text);
}
/*
 * @name   readTEXTData
 * @brief  This function will read the tEXt chunk and put the content on a char *
 *         string. A well formated string is format like that "keyword\0explain...\0"
 * @param  stream The file stream to the PNG file
 * @param  chunk_length The size of the tEXt chunk
 * @return A string who contain both keyword and the explain. If the function failed, it
 *         return NULL
 */
static char	*readTEXTData(FILE *stream, const u32_t chunk_length)
{
	char	*data;

	data = calloc(chunk_length + 1, sizeof(char));
	if (!data)
	{
		writeLog("Failed to allocated memory for tEXt data", LOG_ERROR);
		return (NULL);
	}
	fread(data, sizeof(char), chunk_length, stream);
	if (ferror(stream))
	{
		writeLog("Failed to read tEXt data", LOG_ERROR);
		free(data);
		return (NULL);
	}
	data[chunk_length] = '\0';
	return (data);
}
/*
 * @name   extractTEXTData
 * @brief  This function is like a wrapper for the readTEXTdata and
 *         the parseTEXTData
 * @param  stream The file stream where the PNG file live
 * @param  chunk_length The size of the tEXt chunk
 * @return In success it return a t_text_data struct with every information
 *         parsed. If it failed somewhere it return NULL
 */
t_text_data	*extractTEXTData(FILE *stream, const u32_t chunk_length)
{
	char		*data;
	t_text_data	*text;

	data = readTEXTData(stream, chunk_length);
	if (!data)
		return (NULL);
	text = parseTEXTData(data, chunk_length);
	free(data);
	return (text);
}
/*
 * @name   extractPNGChunk
 * @brief  This function extract information about every chunk on the file
 * @param  stream The file stream where the PNG file live
 * @param  png The t_png struct who store every information about the file
 * @return In success it return a pointer to the png->chunk linked list and
 *         on failure he return NULL
 */
t_ll	*extractPNGChunk(FILE *stream, t_png *png)
{
	t_ll	*node;
	u32_t	length;
	char	type[5] = {0};

	if (!stream || !png)
		return (NULL);

	for (u8_t raw[8] ; fread(raw, sizeof(char), 8, stream) ; )
	{
		length = u32FromBigEldian(raw);
		strncpy(type, (const char *)&raw[4], 4);

		// If we reach the last chunk
		if (strcmp(type, "IEND") == 0)
			break;
		// Create the node who will be associated to the chunk
		node = createEmptyNode();
		if (!node)
		{
			writeLog("Failed to create chunk node", LOG_ERROR);
			return (NULL);
		}
		// Create the struct who contain every information on the chunk
		node->data = calloc(1, sizeof(t_chunk));
		if (!node->data)
		{
			writeLog("Failed to create data for a chunk node", LOG_ERROR);
			free(node);
			return (NULL);
		}
		// Store every information
		((t_chunk *)(node->data))->offset = ftell(stream);
		((t_chunk *)(node->data))->length = length;
		strcpy(((t_chunk *)(node->data))->type , type);
		// If the chunk is a tEXt chunk, we will store on our struct the keword and the explain
		if (strcmp(type, "tEXt") == 0)
		{
			((t_chunk *)(node->data))->text_data = extractTEXTData(stream, length);
			if (!((t_chunk *)(node->data))->text_data)
			{
				free(node->data);
				free(node);
				return (NULL);
			}
		}
		appendNodeEnd(&png->chunk, node);
		// Go at the beginning of the next chunk
		fseek(stream, length + 4, SEEK_CUR);
	}
	// If a read failed
	if (ferror(stream))
	{
		writeLog("Failed to read chunk header", LOG_ERROR);
		return (NULL);
	}
	if (strncmp(type, "IEND", 4) != 0)
	{
		writeLog("Malformed PNG file, missing IEND chunk at the end of the file", LOG_ERROR);
		return (NULL);
	}
	return (png->chunk);
}

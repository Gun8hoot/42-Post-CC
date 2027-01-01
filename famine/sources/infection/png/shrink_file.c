
#include "includes/logger.h"
#include "includes/png.h"
#include "includes/linked_list.h"
#include "includes/types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "sys/stat.h"

static t_ll	*findAuthor(t_ll *head)
{
	t_ll	*current = head;

	for ( ; current ; current = current->next)
	{
		t_chunk	*chunk = current->data;

		if (strcmp(chunk->type, "tEXt") == 0)
		{
			if (strcmp(chunk->text_data->keyword, "Author") == 0)
				break;
		}
	}
	return (current);
}

static bool	shiftFile(FILE *stream, size_t start_location, size_t filesize,
				u32_t chunk_length)
{
	u8_t	buf[4096];
	size_t	old_total;
	size_t	dst;
	size_t	src;
	size_t	remaining;

	if (!stream || start_location < 8)
		return (false);
	old_total = chunk_length + 12;
	dst = start_location - 8;
	src = dst + old_total;
	if (src > filesize)
		return (false);
	remaining = filesize - src;
	while (remaining > 0)
	{
		size_t	n = remaining > sizeof(buf) ? sizeof(buf) : remaining;

		if (fseek(stream, src, SEEK_SET) == -1
			|| fread(buf, 1, n, stream) != n
			|| fseek(stream, dst, SEEK_SET) == -1
			|| fwrite(buf, 1, n, stream) != n)
		{
			writeLog("IO operation failed while removing the old author", LOG_ERROR);
			return (false);
		}
		src += n;
		dst += n;
		remaining -= n;
	}
	if (fflush(stream) == EOF)
	{
		writeLog("Failed to flush the stream", LOG_ERROR);
		return (false);
	}
	if (ftruncate(fileno(stream), filesize - old_total) == -1)
	{
		writeLog("Failed to truncate the stream", LOG_ERROR);
		return (false);
	}
	return (true);
}

bool	shrinkFile(FILE *stream, t_png *png)
{
	t_ll		*author_location;
	t_chunk		*author;
	struct stat	st;

	if (!stream || !png)
		return (false);
	author_location = findAuthor(png->chunk);
	if (!author_location)
		return (true);
	if (fstat(fileno(stream), &st) == -1)
	{
		writeLog("Failed to fstat", LOG_ERROR);
		return (false);
	}
	author = author_location->data;
	return (shiftFile(stream, author->offset, st.st_size,
			author->length));
}

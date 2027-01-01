
#include "includes/famine.h"
#include "includes/lib.h"
#include "includes/logger.h"
#include "includes/png.h"
#include "includes/types.h"
#include <netinet/in.h>
#include <stdbool.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

#define CRC32_POLYNOMIAL 0xEDB88320u

static const u32_t	*crc32Table(void)
{
	static u32_t	table[256];
	static bool		ready = false;
	u32_t			crc;
	u32_t			i;
	u32_t			j;

	if (ready)
		return (table);
	i = 0;
	while (i < 256)
	{
		crc = i;
		j = 0;
		while (j < 8)
		{
			if (crc & 1u)
				crc = (crc >> 1) ^ CRC32_POLYNOMIAL;
			else
				crc >>= 1;
			j++;
		}
		table[i] = crc;
		i++;
	}
	ready = true;
	return (table);
}

/*
 * @name   crc32Update
 * @brief  Continue a CRC-32 (PNG/zlib flavor) computation over a buffer.
 * @param  crc  The CRC of the previous chunk of data, or 0 to start fresh
 * @param  data The bytes to add to the CRC
 * @param  len  Number of bytes in data
 * @return The running CRC-32, ready to be passed to the next call or written
 */
u32_t	crc32Update(u32_t crc, const u8_t *data, size_t len)
{
	const u32_t	*table;
	size_t		i;

	table = crc32Table();
	crc = ~crc;
	i = 0;
	while (i < len)
	{
		crc = table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
		i++;
	}
	return (~crc);
}

/*
 * @name   crc32Chunk
 * @brief  Compute the CRC of a PNG chunk, as defined by the spec: the CRC is
 *         calculated over the 4-byte chunk type followed by the chunk data
 *         (the length field is excluded).
 * @param  type The 4-byte chunk type (e.g. "tEXt", "IEND")
 * @param  data The chunk data
 * @param  len  Number of bytes in data
 * @return The CRC-32 of the chunk, stored in host byte order
 */
u32_t	crc32Chunk(const u8_t type[4], const u8_t *data, size_t len)
{
	return (crc32Update(crc32Update(0, type, 4), data, len));
}

static bool	writeIEND(FILE *stream)
{
	u8_t	iend[12] = { '\0', '\0', '\0', '\0', 'I', 'E', 'N', 'D', '\xae', '\x42', '\x60', '\x82' };
	u8_t	writted;

	if (!stream)
		return (false);

	fseek(stream, 0, SEEK_END);
	if (ferror(stream))
	{
		writeLog("Failed to seek at the end of the file", LOG_ERROR);
		return (false);
	}
	writted = fwrite(iend, sizeof(char), 12, stream);
	if (ferror(stream) || writted != 12)
	{
		writeLog("Failed write the IEND chunk at the end of the file", LOG_ERROR);
		return (false);
	}
	return (true);
}

static bool	writeSignature(FILE *stream)
{
	size_t	written;
	size_t	to_write = 4 + 4 + PNG_SIGNATURE_LEN + 4;
	u32_t	length;
	u32_t	crc;
	u8_t	*data;

	if (!stream)
		return (false);

	data = calloc(to_write, sizeof(u8_t));
	if (!data)
	{
		writeLog("Failed to allocated memory for the Author tEXt chunk data", LOG_ERROR);
		return (false);
	}
	length = htonl(PNG_SIGNATURE_LEN);
	crc = htonl(crc32Chunk((const u8_t *)"tEXt",
				(const u8_t *)PNG_SIGNATURE, PNG_SIGNATURE_LEN));
	memcpy(data, &length, sizeof(u32_t));
	memcpy(&data[sizeof(u32_t)], "tEXt", sizeof(u32_t));
	memcpy(&data[sizeof(u32_t) * 2], PNG_SIGNATURE, PNG_SIGNATURE_LEN);
	memcpy(&data[sizeof(u32_t) * 2 + PNG_SIGNATURE_LEN], &crc, sizeof(u32_t));

	written = fwrite(data, sizeof(u8_t), to_write, stream);
	free(data);
	if (ferror(stream) || written != to_write)
	{
		writeLog("Failed to write the new Author chunk", LOG_ERROR);
		return (false);
	}
	return (true);
}

bool	injectChunk(FILE *stream, t_png *png)
{
	if (!stream || !png)
		return (false);

	fseek(stream, -12, SEEK_END);
	if (ferror(stream))
	{
		writeLog("Failed to seek at the end of the file", LOG_ERROR);
		return (false);
	}
	if (!writeSignature(stream))
	{
		writeLog("Failed to write the signature chunk", LOG_ERROR);
		return (false);
	}
	if (!writeIEND(stream))
	{
		writeLog("Failed to write the IEND chunk at the end of the file", LOG_ERROR);
		return (false);
	}
	return (true);
}

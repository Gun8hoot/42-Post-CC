
#pragma once

#include "includes/types.h"
#include <stddef.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdbool.h>


size_t	fn_strlen(const char *str);
uint8_t	fn_strcmp(const char *str1, const char *str2);
size_t	freadFromBeginning(FILE *stream, size_t start_location, size_t n, void *location, bool *error);
char	*fn_readLine(FILE *stream, char delim);
u32_t	fn_btol32(const u8_t buff[4]);
u32_t	fn_ltob32(const u8_t buff[4]);

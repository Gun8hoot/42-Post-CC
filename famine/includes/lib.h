
#pragma once

#include <stddef.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdbool.h>

#define GETWORD_BUFFER_SIZE 8


size_t	fn_strlen(const char *str);
uint8_t	fn_strcmp(const char *str1, const char *str2);
void	safeFree(void *ptr);
size_t	freadFromBeginning(FILE *stream, size_t start_location, size_t n, void *location, bool *error);

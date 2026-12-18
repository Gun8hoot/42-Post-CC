
#pragma once
#include <stddef.h>
#include <inttypes.h>

size_t	fn_strlen(const char *str);
uint8_t	fn_strcmp(const char *str1, const char *str2);
void	safeFree(void *ptr);


#pragma once

#include <unistd.h>
#include <stdbool.h>

typedef enum { ERROR, WARNING, INFO } t_log_level;

ssize_t	writeLog(const char *message, const t_log_level level);
char	*craftLog(const char *message, ...);
bool	openLog(const char *filepath);
void	closeLog(void);
bool	getStateLog(void);


#pragma once

#include <unistd.h>
#include <stdbool.h>

typedef enum { LOG_ERROR, LOG_WARNING, LOG_INFO } t_log_level;

ssize_t	writeLog(const char *message, const t_log_level level);
char	*craftLog(const char *message, ...);
bool	openLog(const char *filepath);
void	closeLog(void);
bool	getStateLog(void);

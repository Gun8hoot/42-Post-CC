
#include "includes/logger.h"
#include "includes/lib.h"
#include <stdarg.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/file.h>
#include <unistd.h>

static FILE *g_log_file = NULL;
static char *old_buffer = NULL;

inline bool	getStateLog(void)
{
	return (g_log_file != NULL);
}

char	*craftLog(const char *format, ...)
{
	va_list	va;
	va_list	copy;
	char	*buffer;
	int		required;

	if (!format)
		return (NULL);
	if (old_buffer)
	{
		free(old_buffer);
		old_buffer = NULL;
	}
	va_start(va, format);
	va_copy(copy, va);
	required = vsnprintf(NULL, 0, format, copy);
	va_end(copy);
	if (required < 0)
	{
		va_end(va);
		return (NULL);
	}
	buffer = malloc((size_t)required + 1);
	if (!buffer)
	{
		va_end(va);
		return (NULL);
	}
	vsnprintf(buffer, (size_t)required + 1, format, va);
	va_end(va);
	old_buffer = buffer;
	return (buffer);
}

void	closeLog(void)
{
	if (old_buffer)
	{
		free(old_buffer);
		old_buffer = NULL;
	}
	if (g_log_file)
		fclose(g_log_file);
}

bool	openLog(const char *filepath)
{
	g_log_file = fopen(filepath, "a+");
	if (!g_log_file)
		return (false);
	if (flock(g_log_file->_fileno, LOCK_EX | LOCK_NB) != 0)
	{
		closeLog();
		return (false);
	}
	return (true);
}

ssize_t	writeLog(const char *message, const t_log_level level)
{
	if (!g_log_file)
	{
		errno = EINVAL;
		return (0);
	}

	char	*level_msg[] = { "ERROR", "WARNING", "INFO", "DEBUG" };
	char	buffer[128];
	char	time_buffer[64];
	time_t	tm = time(NULL);
	struct tm	*tm_info = localtime(&tm);

	errno = 0;

	if (!message)
	{
		errno = ENODATA;
		return (-1);
	}
	if (!tm_info || strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info) == 0)
		strcpy(time_buffer, "-1");
	snprintf(buffer, 128, "[%s] %s | %s\n", level_msg[level], time_buffer, message);
	size_t written = fwrite(buffer, sizeof(char), fn_strlen(buffer), g_log_file);
	if (ferror(g_log_file) || written != fn_strlen(buffer))
		return (-1);
	return (written);
}

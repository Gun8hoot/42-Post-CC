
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

/*
 * @name   getStateLog
 * @brief  This function is used to know if the logging file is open or not
 * @return True if the file is still open (use closeLog to close it properlly),
 *         false if the file is not currently open
 */
inline bool	getStateLog(void)
{
	return (g_log_file != NULL);
}
/*
 * @name   craftLog
 * @brief  This function craft the error message who will be display on the
 *         log file. The error message is an allocated string, but the caller
 *         should not care about it because the logging system take care of it
 *         when we craft an another message or if the file is close using
 *         closeLog.
 * @param  format the string who will be formated
 * @param  ... every parameter you need to format it
 */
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
/*
 * @name   closeLog
 * @brief  This function properly close the output and flush the buffer
 */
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
/*
 * @name   openLog
 * @brief  Open the logging file and put a lock on the file
 * @param  filepath The filepath where the logging file is living
 * @return It return true if the file has correcly been opened or false if
 *         the file was not correclty open or if the file was not lock correcly
 */
bool	openLog(const char *filepath)
{
	// a+ open the file on read/write/append (write/append doesnt exist using stream)
	g_log_file = fopen(filepath, "a+");
	if (!g_log_file)
		return (false);
	// flock is a Linux syscall that allow us to put a lock on a file to avoid
	// that two process modify the file.
	if (flock(g_log_file->_fileno, LOCK_EX | LOCK_NB) != 0)
	{
		// If the lock failed or the file is already lock by an another famine process
		closeLog();
		return (false);
	}
	return (true);
}
/*
 * @name   writeLog
 * @brief  Write the message on the log file
 * @param  message The formated log message
 * @param  level   The level of the log
 * @return The number of character written on the file.
 *         /!\ The number of written character is not equal to the length of
 *         message /!\
 */
ssize_t	writeLog(const char *message, const t_log_level level)
{
	if (!g_log_file)
		return (0);

	char	*level_msg[] = { "ERROR", "WARNING", "INFO" };
	char	*buffer;
	size_t	buffer_size;
	char	time_buffer[64];
	time_t	tm = time(NULL);
	struct tm	*tm_info = localtime(&tm);

	if (!message || level < LOG_ERROR || level > LOG_INFO)
		return (-1);

	// Put the current time on a human readable format
	if (!tm_info || strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info) == 0)
		strcpy(time_buffer, "-1");

	// Allocate memory for the buffer
	// The "random" 7 is " []|\n" character
	buffer_size = 7 + fn_strlen(level_msg[level]) + fn_strlen(time_buffer) + fn_strlen(message) + 1;
	buffer = calloc(1, sizeof(char) * buffer_size);
	if (!buffer)
		return (-1);

	// Create the buffer
	snprintf(buffer, buffer_size, "[%s] %s | %s\n", level_msg[level], time_buffer, message);

	// Write the buffer on the file
	size_t written = fwrite(buffer, sizeof(char), buffer_size - 1, g_log_file); // Write the buffer without the \0
	free(buffer);
	if (ferror(g_log_file) || written != buffer_size)
		return (-1);
	return (written);
}

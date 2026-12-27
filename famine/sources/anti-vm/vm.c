
#include "includes/cpu.h"
#include "includes/famine.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

float calculateTrustScore(int total)
{
	float	trustScore = 0.0f;
	(void)total;

	return (trustScore);
}

// t_check_env	checkUptime(void)
// {
// 	FILE *stream = fopen("/proc/uptime", "r");
// 	char *nb;
// 	char	buffer[8];
// 	size_t	readed;
//
// 	// If we cannot opent the file
// 	if (!stream)
// 		return (FAILED_CHECK_ENV);
//
// 	nb = malloc(sizeof(char) * 8);
// 	if (!nb)
// 		return (FAILED_CHECK_ENV);
//
// 	while (1)
// 	{
// 		readed = fread(&buffer, sizeof(char), 8, stream);
// 		if (readed != 8 || ferror(stream))
// 		{
// 			free(nb);
// 			return (FAILED_CHECK_ENV);
// 		}
// 		memcpy(&nb[readed], buffer, 8);
// 	}
// 	return (true);
// }
//
bool	isVm(void)
{
	int score = 0;
	(void)score;

	if (checkHypervisorByte())
		return (true);
	if (!calculateCPULatency())
		return (true);
	return (false);
}

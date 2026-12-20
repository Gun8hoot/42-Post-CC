
#include "includes/famine.h"

int	main(void)
{
	if (isVm())
		return (0);
	crawl(TEMP1_PATH, 0);
	return (0);
}

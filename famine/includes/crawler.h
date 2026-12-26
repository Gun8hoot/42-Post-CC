
#pragma once

#include <unistd.h>

typedef enum e_crawling_status
{
	CRAWLER_ERROR = 0,
	CRAWLER_CONTINUE,
	CRAWLER_STOP
} t_crawling_status;

t_crawling_status	crawl(char *current_location, size_t iteration);
void				infect(const char *filepath);

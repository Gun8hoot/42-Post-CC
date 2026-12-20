
#pragma once

#include <sys/socket.h>
#include <sys/poll.h>
#include <netinet/in.h>

#define PORT 4444
#define PASSWORD "hard_password"

typedef struct s_client
{
	int				fd;
	struct pollfd	pfd;
} t_client;

typedef struct s_server
{
	int					sk;
	struct sockaddr_in	addr;
	t_client			client[1024];
} t_server;


#include "includes/c2.h"
#include <stdbool.h>
#include <sys/socket.h>

// static bool	init_server(t_server *server)
// {
// 	server->sk = socket(AF_INET, SOCK_STREAM, 0);
// 	if (!server->sk)
// 		return (false);
//
// 	server->addr.sin_family = AF_INET;
// 	server->addr.sin_port = htons(PORT);
// 	server->addr.sin_addr.s_addr = INADDR_ANY;
//
// 	if (bind(server->sk, (const struct sockaddr *)&server->addr, sizeof(server->addr)) < 0)
// 		return (false);
// 	if (listen(server->sk, int n))
// 	return (true);
// }
//
// void	server(void)
// {
// 	t_server server = { 0 };
//
// 	if (!init_server(&server))
// 		goto epilogue;
//
// 	epilogue:
// 		return;
// }

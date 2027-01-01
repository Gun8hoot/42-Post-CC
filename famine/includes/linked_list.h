
#pragma once

typedef struct s_ll
{
	void		*data;
	struct s_ll	*next;
} t_ll;


 void	destroyList(t_ll **list);
 void	destroyListWFunction(t_ll **list, void (*func)(void *data));
 t_ll	*createNode(void *data);
 t_ll	*createEmptyNode(void);
 t_ll	*appendNodeBegin(t_ll **head, t_ll *node);
 t_ll	*appendNodeEnd(t_ll **head, t_ll *node);

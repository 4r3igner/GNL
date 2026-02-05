#ifndef GET_LINE_H
# define GET_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

/*
** Internal buffer list structure
** (not part of the public API, but shared between .c files)
*/
typedef struct buff_list
{
	char				*content;
	struct buff_list	*next;
}	t_list;

/*
** Public API
*/
char	*get_next_line(int fd);

/*
** Utils shared between get_line.c and get_line_utils.c
*/
int   len(char *src);
int   mem_set(char *buff, int s);
int   memset_after(char *buff, int s);
int   rewriting(char *src, int n);

t_list  *ft_lstnew(void *content);
t_list  *ft_lstlast(t_list *lst);
void    ft_lstadd_back(t_list **alst, t_list *new);
void    ft_lstadd_front(t_list **alst, t_list *new);
void    ft_lstdelone(t_list *lst, void (*del)(void *));
void    ft_lstclear(t_list **lst, void (*del)(void *));
int     ft_lstsize(t_list *lst);
void    del(void  *content);
#endif


#ifdef GET_LINE_BONUS_H
#define GET_LINE_BONUS_H

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

typedef struct bonus_part
{
  int                 fd;
  char                *stash;
  struct  bonus_part  *next;
}t_list;

t_list  *ft_lstnew(void   *stash);
void    ft_lstadd_back(t_list **head, t_list  *new);
void    ft_lstclear(t_list  *head, void (*del)(void *));
void    ft_lstclear(t_list  **head,void(*del)(void *));


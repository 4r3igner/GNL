#include "get_line_bonus.h"

void  del(void  *content)
{
  if(content)
    free(content);
}

t_list  *ft_lstnew(void *content)
{
  t_list  *new;
  new = malloc(sizeof(t_list));
  if(!new)
    return NULL;
  new->stash = content;
  new->next = 0;

  return new;
}

void  ft_lstadd_back(t_list **head,t_list *new)
{
  t_list  *last;

  if(head)
  {
    if(*head)
    {
      while(*head)
        last = last->next;
      last->next = new;
    }
    else 
      *head = new;
  }
}

void ft_lstdelone(t_list  *head, void (*del)(void*))
{
  if(!del)
    return;
  if(head)
  {
    (*del)(lst->content);
    free(lst);
  }
}

void  ft_lstclear(t_list  **head, void (*del)(void*))
{
  t_list  *temp;

  if(!head || !del)
    return;
  while (*head)
  {
    temp = (*head)->next;
    ft_lstdelone(*head, del);
    *lst = temp;
  }
}



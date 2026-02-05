#include "get_line.h"



int   len(char  *src)
{
  if(!src)
    return 0;
  int i;
  i = 0;
  while(src[i])
    i++;
  return i;
}

int mem_set(char *buff, int s){
  while(s>1)
  {
    *buff = '\0';
    buff++;
    s--;
  }
  *buff = '\0';
  return 1;
}

int memset_after(char *buff, int s)
{
   while(buff[s])
  {
    buff[s] = '\0';
    s++;
  }
}

int rewriting(char  *src, int n){
  int i;
  i = 0;
  while(src[i])
  {
    if (i >= n)
      src[i] = '\0';
    i++;
  }
  return 1;
} 

void    ft_lstdelone(t_list *lst, void (*del)(void*))
{
if (!del)
		return ;
	if (lst)
	{
		(*del)(lst->content);
		free(lst);
	}
}

void    ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*tmp;

	if (!del || !lst)
		return ;
	while (*lst)
	{
		tmp = (*lst)->next;
		ft_lstdelone(*lst, del);
		*lst = tmp;
	}
}

t_list    *ft_lstlast(t_list *lst)
{
	while (lst)
	{
		if (!lst->next)
			return (lst);
		lst = lst->next;
	}
	return (lst);
}

void    ft_lstadd_back(t_list **alst, t_list *new)
{
	t_list	*last;

	if (alst)
	{
		if (*alst)
		{
			last = ft_lstlast(*alst);
			last->next = new;
		}
		else
			*alst = new;
	}
}

void  ft_lstadd_front(t_list **alst, t_list *new)
{
	if (alst)
	{
		if (*alst)
			new->next = *alst;
		*alst = new;
	}
}

t_list    *ft_lstnew(void *content)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (new == NULL)
		return (NULL);
	new->content = content;
	new->next = 0;
	return (new);
}

int ft_lstsize(t_list *lst)
{
	size_t	i;

	i = 0;
	while (lst)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}

void   del(void  *content)
{
  if (content)
    free(content);
}



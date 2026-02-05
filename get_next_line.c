#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>

typedef struct buff_list
{
  char                *content;
  struct buff_list    *next; 
}                     t_list;



int   len(char  *src)
{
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

	if (!del || !lst || !*lst)
		return ;
	while (lst && *lst)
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

int main()
{
  t_list  *head;
  head = NULL;

  //creating the buffer that will be parsed in the first node as the reminder 
  //of the read function when it will encounter a new line
  //aslong with buffer size variable
  int buff_i;
  buff_i = 1;
  char  *first_buff;
  first_buff = malloc(sizeof(char) * buff_i);
  if (first_buff == NULL)
    return 1;
  first_buff[0] = '\0';
  
  //now creating and initializing the file descriptor
  //initializing the the read()
  //and creating the while loop with it's flag  -- for now;
  int flag;
  int fd;

  fd = open("test.txt",O_RDONLY);
  flag = 1;
  while(flag == 1)
  {
    t_list  *new;
    new = 0;
    //creating the buffer that will get the fetched result from read
    char *buff;
    buff = malloc(sizeof(char)*20);
    if (buff == NULL)
      return 3;
    mem_set(buff,20);
    //initializing a variable that will know how many bytes of charatcer have
    //been read; --- later;
    read(fd,buff,19);
    //buffer indexing
    int i;
    int ii;

    ii = 0;
    i = 0;
    //remider value
    int j;
    j = 0;
    //len buffer variable
    int size;
    size = 0;
    //checking for the 'new line' charcater in the while loop
    while(buff[i])
    {
      if (buff[i] == '\n')
      {
        //set the flag to zero
        flag = 0;

        printf("last buffer before changes: %s\n", buff);

        size = len(buff);
        j = size - i;
        //freeing the first_buff and malloc-ing a new size for it 
        free(first_buff);
        first_buff = malloc(sizeof(char)*j);
        if (first_buff == NULL)
          return 2;
        mem_set(first_buff,j);
        //transfering the date after new line in the fisrt buffer
        while(ii<j)
        {
          i++;
          first_buff[ii] = buff[i];
          ii++;
        }
        printf("First buffer: %s\n",first_buff);
        //now changing the buffer that encounters new line.
        memset_after(buff,size-j);

        printf("last buffer after changes: %s\n",buff);
      
        //and now creating a node that will move at the begining 
        t_list  *first_node;
        first_node = ft_lstnew(first_buff);
        ft_lstadd_front(&head,first_node);
        break;
      }
      i++;
    }
    //if the new line is not encountered we just create a node 
    //and add the buff in it's content
    new = ft_lstnew(buff);
    ft_lstadd_back(&head,new);
  }

  t_list  *temp;
  temp = head;

  temp = temp->next;
  while(temp != NULL )
  {
    printf("%s",temp->content);
    temp = temp->next;
  }

}



/*
int main()
{
  t_list  *head = NULL;
  t_list  *new;

  int fd;
  char buff[256];
  fd = open("test.txt", O_RDONLY);
  read(fd,buff,15);
  buff[15] = '\0';
  //new = ft_lstnew(buff); 
  ft_lstadd_back(&head,ft_lstnew(buff));
  printf("%s\n\n", new->content);

  return 0;

}
*/

/*
int main(){
  int fd;
  int buff_s;
  buff_s = 20
  char buff[buff_s];
  int char_end;

  fd = open("test.txt", O_RDONLY);
  int i;
  int j;
  j = 1;
  while(char_end = read(fd,buff,10))
  {
    i = 0;
    buff[char_end] = '\0';
    while (buff[i]){
      if (buff[i] == '\n'){
        printf("Found the new line Nr.%d\n",j);
        printf("%d\n\n", i);
        j++;
      }
      i++;
    }
  }

  return 0;
 }
*/
/*
int main()
{
  char *buff;
  int n = 10;
  buff = malloc(sizeof(char) * n);
  
  int fd;
  fd = open("test.txt", O_RDONLY);
  read(fd,buff,n);
  free(buff);
  n = 30;
  buff = malloc(sizeof(char) * n);
  read(fd,buff,n);
  printf("%s", buff);
  free(buff);
  return 0;
}

*/

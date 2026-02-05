#include "get_line.h"
#include <stdio.h>

char	*ft_strcopy(unsigned char *src, char *dest)
{
	int i;
	i = 0;
	dest = malloc(sizeof(char) * len((char *)src) + 1);
	if (!dest)
		return NULL;
	while(src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] ='\0';

	return dest;
}

int final_len(t_list  **head)
{
  int size;
  size = 1;
  int i;

  t_list *temp;
  temp = *head;
  while(temp)
  {
    i = 0;
    while(temp->content && temp->content[i])
    {
      if(temp->content[i] == '\n')
        return size;
      i++;
      size++;
    }
    temp = temp->next;
  }
  return size;
}

char  *substr(char  *src,int  begin, int end)
{
  if(!src || begin > end || begin < 0)
    return NULL;
  int lenght;
  lenght = end - begin;

  char  *string;
  string = malloc(sizeof(char) * lenght + 1);
  if (string == NULL)
    return NULL;

  int i;
  i = 0;
  while(i < lenght)
  {
    string[i] = src[begin];
    i++;
    begin++;
  }

  string[lenght] = '\0';

  return string;
}

int is_line(t_list *head)
{
  int i;

  i = 0;
  while (head->content[i])
  {
    if (head->content[i] == '\n')
      return i;
     i++;
  }
  head = head->next;
  
  return -1;
}

/*
int is_line(t_list *head)
{
  if (!head || !head->content || head->content[0] == '\0')
    return -1;

  int i;
  i = 0;
  while(head->content[i])
  {
    if (head->content[i] == '\n')
      return i;
    i++;
  }
  return -1;
}
*/

int size_content(t_list *head)
{
  int i;
  i = 0;
  char *pointer;
  pointer = head->content;
  while (pointer[i])
    i++;
  return i;
}


char  *loop_1(t_list **head, char   *final_line, int  total_size, int met_line)
{
  t_list *new;

  final_line = substr((*head)->content,0,met_line + 1);
  total_size = size_content(*head);
  char  *dup;
  dup = substr((*head)->content,0,total_size);
  ft_lstclear(head,(*del));
  new = ft_lstnew(substr(dup,met_line + 1,total_size));
  free(dup);
  ft_lstadd_back(head,new);

  return final_line;
}


char  *assembling_loop(t_list **head, char  *src)
{
  t_list  *temp;
  temp = *head;
  int size;
  size = 0;
  int i;
  while(temp)
  {
    i = 0;
    while(temp->content && temp->content[i])
    {
      src[size] = temp->content[i];
      if (temp->content[i] == '\n')
      {
        src[size + 1] = '\0';
        return src;
      }
      i++;
      size++;
    }
    temp = temp->next;
  }
  src[size] = '\0';
  return src;
}



char  *get_next_line(int fd)
{
  static  t_list  *head = NULL;
  t_list  *new;
  int total_size = 0;
  int buff_size = 10;
  char  *stash = NULL;
  char  *buff;
  char  *final_line;
  int   fetched;

  //logica pentru a verifica noua linie in stash
  if (head != NULL && head->content && head->content[0])
  {
     int met_line = is_line(head);
     if (met_line >= 0)
     {
   // total_size = final_len(&head);
        return loop_1(&head,final_line,total_size,met_line);
     }
      
   }

  //loop-ul principal care extrage byt-urile
  int flag;
  flag = 1;
  int   i;
  while(flag)
  {
    buff = malloc(sizeof(char) * buff_size + 1);
    if (!buff)
      return NULL;

    if ((fetched = read(fd, buff,buff_size)) == 0)
    {
      flag = 0;
    }
    else if(fetched > 0)
    {
      i = 0;
      buff[fetched] = '\0';
      while(i < fetched)
      {
        if(buff[i] == '\n')
        {
          char  *temp;
          temp = ft_strcopy((unsigned char*) buff, temp);
	        free(buff);
          stash = substr(temp,i+1,fetched);
          buff = substr(temp,0,i + 1);
	        free(temp);
          flag = 0;
          break;
        }
        i++;
      }
      //updating the total size of the final's string

      //adding the buff's content in the node's body;
      new = ft_lstnew(buff);
      ft_lstadd_back(&head,new);
    }
  }

  if(head->content[0] == '\0' && fetched == 0)
  {
    free(buff);
    ft_lstclear(&head,del);
    return NULL;
  }

  total_size = final_len(&head);

  if(total_size - 1 < 0)
  {
    ft_lstclear(&head,del);
    return NULL;
  }

  //now malloc-ing the final string and fetching the neext line
  final_line = malloc(sizeof(char) * total_size + 1);
  if (!final_line)
    return NULL;
  final_line[total_size] = '\0';
  /*
  t_list  *temp;
  temp = head;
  int j;
  j = 0;
  while(j < total_size)
  {
    while(temp)
    {
      i = 0;
      while(temp->content[i])
      {
        final_line[j] = temp->content[i];
        i++;
        j++;
      }
      temp = temp->next;
    }
  }
  */

  final_line = assembling_loop(&head,final_line);

  ft_lstclear(&head,(*del));
  new = ft_lstnew(stash);
  ft_lstadd_back(&head,new);
  

  return final_line;
}


int main()
{
  int fd = open("text.txt", O_RDONLY);
  //get_next_line(fd);
  //
  /*
  t_list  *head;
  t_list  new;
  t_list  last;

  char buff_1[16] = "Acum vin acasa";
  char buff_2[18] = "Iti promit amuia";

  new.content = buff_1;
  last.content = buff_2;

  head = &new;
  new.next = &last;
  last.next = NULL;



  char *buff = "Mama venise casa!";
  printf("The lenght of the string: %d\n", len(buff));
  printf("Testing the substring function: %s\n", substr(buff,5,20));
  printf("Testing the second substring function: %s\n", substr(buff,2,5));
  char *new_buff;
  new_buff = substr(buff,7,15);
  printf("Testing another case: %s\n", new_buff);

  t_list  *temp;
  temp = head;

  char final_buff[100];

  int jj;
  jj = 0;
  while(temp)
  {
    int j;
    j = 0;
    while(temp->content[j])
    {
      final_buff[jj] = temp->content[j];
      jj++;
      j++;
    }
    temp = temp->next;
  }

  printf("Testez acesta: %s\n", final_buff);

  //printf("This is the lenght of the node: %d\n", ft_lstsize(head));

  char  *line;
  while((line = get_next_line(fd)) != NULL)
  {
    printf("%s\n", line);
    free(line);
  }
  close(fd);
  return 0;

  */

 // char  *src = "mama\nfiu";
 // int i;
 // i = 0;
 // while(src[i] != '\n')
  //  i++;
  //char  *changed = substr(src,5,len(src));
 // if (changed == NULL)
  //  printf("Error");
 // else
   // printf("%s",changed);

 // src = substr(src,0,i);
 // printf("\n%s", src);
  
  char  *line;
  while((line = get_next_line(fd)) != NULL)
  {
    printf("%s",line);
    free(line);
  }

  close (fd);
  

 
  return 0;
}


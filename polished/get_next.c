#include "get_line.h"
#include <stdio.h>

char  *substr(char  *src,int  begin, int bytes)
{
  if(!src)
    return NULL;
  int lenght = len(src);
  if (lenght < begin + bytes)
    lenght = lenght - begin;
  else
    lenght = bytes;

  char *string;
  string = malloc(sizeof(char) * lenght + 1);
  if (string == NULL)
    return NULL;
  string[lenght] = '\0';

  int i;
  i = 0;
  while (i < lenght ){
    string[i] = src[begin];
    begin++;
    i++;
  }

  return string;
}

int   *is_new_line(t_list  *head)
{
  if (!head)
    return NULL;

  static int buff[3];
  buff[2] = '\0';

  int i;
  int j;
  j = 0;
  while(j != 1 && head)
  {
    i = 0;
    while(head->content[i])
    {
      if(head->content[i] == '\n')
      {
        j = 1;
        break;
      }
      i++;
    }
    head = head->next;
  }
  buff[0] = j;
  if( j == 1)
    buff[1] = i;
  else
    buff[1] == 0;
  return buff;
}

int get_line_size(t_list *head)
{
    int size = 0;
    int i;

    while (head)
    {
        i = 0;
        while (head->content[i])
        {
            size++;
            if (head->content[i] == '\n')
                return (size);
            i++;
        }
        head = head->next;
    }
    return (size);
}

int has_newline(t_list *head)
{
    int i;

    if (!head)
        return (0);
    while (head)
    {
        i = 0;
        while (head->content[i])
        {
            if (head->content[i] == '\n')
                return (1);
            i++;
        }
        head = head->next;
    }
    return (0);
}

char *get_next_line(int fd)
{
    static t_list *head = NULL;
    char          *line;
    int           buff_size = 20; // Normal local variable
    int           read_bytes;
    char          *buffer;

    if (fd < 0 || read(fd, 0, 0) < 0)
        return (NULL);

    // 1. READ LOOP: Add to list until we see a '\n'
    while (!has_newline(head))
    {
        buffer = malloc(sizeof(char) * (buff_size + 1));
        if (!buffer) return (NULL);

        read_bytes = (int)read(fd, buffer, buff_size);
        if (read_bytes <= 0)
        {
            free(buffer);
            break;
        }
        buffer[read_bytes] = '\0';
        ft_lstadd_back(&head, ft_lstnew(buffer));
    }

    if (!head) return (NULL);

    // 2. EXTRACT LINE: Calculate size and malloc
    int len = 0;
    t_list *tmp = head;
    while (tmp)
    {
        int i = 0;
        while (tmp->content[i])
        {
            len++;
            if (tmp->content[i++] == '\n') { tmp = NULL; break; }
        }
        if (tmp) tmp = tmp->next;
    }
    
    line = malloc(sizeof(char) * (len + 1));
    if (!line) return (NULL);

    // 3. COPY TO LINE: Transfer characters from list to string
    int i = 0;
    int j = 0;
    while (head)
    {
        i = 0;
        while (head->content[i])
        {
            line[j++] = head->content[i];
            if (head->content[i] == '\n')
            {
                // 4. GENERATE STASH: Save the remainder for next call
                t_list *next_node = head->next;
                char *rem = substr(head->content, i + 1, 1000000); // Copy till end
                
                // Clean up the node we just finished
                free(head->content);
                free(head);
                
                if (rem && rem[0] != '\0')
                    head = ft_lstnew(rem);
                else
                {
                    free(rem);
                    head = next_node;
                }
                line[j] = '\0';
                return (line);
            }
            i++;
        }
        // Move to next node and free current one
        t_list *tmp_next = head->next;
        free(head->content);
        free(head);
        head = tmp_next;
    }
    line[j] = '\0';
    return (line);
}

int main()
{
  int fd = open("text.txt", O_RDONLY);
  char  *string;
  while((string = get_next_line(fd))!=NULL)
  {
    printf("%s\n", string);
    free(string);
  }
  close(fd);
  return 0;
}

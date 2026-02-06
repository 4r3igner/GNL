#include "get_line.h"
#include <stdio.h>

char  *get_next_line(int fd)
{
  static char *stash;
  char  *buff;
  char  *finalLine;

  if(fd < 0 || BUFFER_SIZE <= 0)
    return NULL;

  buff = malloc(sizeof(char) * BUFFER_SIZE + 1);
  if (!buff)
    return NULL;

  if(!stash)
  {
    stash = malloc(sizeof(char) * 1);
    if (!stash)
      return NULL;
    stash[0] = '\0';
  }

  stash = readAndStore(fd,buff,stash);
  free(buff);
  if(!stash || *stash == '\0')
  {
    if(stash)
    {
      free(stash);
      stash = NULL;
    }
    return NULL;
  }

  finalLine = extractLine(stash);

  stash = cleanStash(stash);

  return finalLine;
}

int main()
{
  int fd;
  fd = open("text.txt", O_RDONLY);
  
  char  *line;
  while((line = get_next_line(fd)) != NULL)
  {
    printf("%s",line);
    free(line);
  }
  return 0;
}

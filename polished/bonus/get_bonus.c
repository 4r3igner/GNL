#include "get_line_bonus.h"
#include "stdio.h"

char  *addString(char *src_1, char  *src_2);
{
  if (!src_1 || src_2)
    return NULL;

  char  *newStf(dest)
  int size;
  size = len(dest) + len(src);
  newString = malloc(sizeof(char) * size + 1);
  if(!newString)
    return NULL;

  int i;
  int j;
  i = 0;
  j = 0;

  while(src)
  {
    newString[i] = src[j];
    i++;
    j++;
  }

  j = 0;
  while (dest)
  {
    newString[i] = dest[j];
    i++;
    j++;
  }

  newString[i] ='\0';

  free(src_1);
  free(src_2);
  return newString;
}

char  *subString(unsigned char  *src, int begin, int end)
{
  if(!src || begin >= end)
    return NULL;
  
  int bytesToCopy;
  bytesToCopy = end - begin;

  char  *newString;
  newString = malloc(sizeof(char) * bytesToCopy + 1);
  if (!newString)
    return NULL;

  int i;
  i = 0;
  while (i < bytesToCopy)
  {
    newString[i] = src[begin];
    i++;
    begin++;
  }

  newString[i] = '\0';

  return newString;
}

int   get_line_bonus(int fd)
{
  t_list  *head;
  head = NULL;

  int   buffSize;
  buffSize = 2;

  char *finalLine;

  int fetched;

  int start;
  start = 1;
  while(start)
  {
    char  *buff;
    buff = malloc(sizeof(char) * buffSize + 1);
    if (!buff)
      return NULL;
    if((fetched = read(fd,buff,buffSize) == 0))
      //logic for EOF 
      //
    else if (fetched > 0)
    {
      buff[fetched] = '\0';
      int i;
      i = 0;
      while(i < fetched)
      {
        if (buff[i] == '\n')
        {

        }
      }
    }
  }
}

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

char  *subString(char *src, int begin, int end)
{
  if(!src || begin >= end)
  {
    free(src);
    return NULL;
  }

  int size;
  size = end - begin;
  char  *newString;
  newString = malloc(sizeof(char) * size + 1);
  if(!newString)
  {
    free(src);
    return NULL;
  }

  int i;
  i = 0;
  while(i<size)
    newString[i++] = src[begin++]; 

  newString[i] = '\0';
  free(src);
  return newString;
}

char  *cleanStash(char *src)
{
  int i = 0;
  int fullSize;
  fullSize = len(src);

  while(src[i] != '\n' && src[i] != '\0')
    i++;

  if(!(src[i]))
  {
    free(src);
    return NULL;
  }
  return subString(src,i+1,fullSize);
}

char  *extractLine(char *src)
{
  int i;
  i = 0;
  if(!(src) || !(src[0]))
    return NULL;

  while(src[i] != '\n' && src[i])
    i++;

  char  *line;
  int isNewLine;
  isNewLine = (src[i] == '\n');
  line = malloc(sizeof(char) * (i + isNewLine + 1));
  if(!line)
    return NULL;

  int j = 0;
  while(j < i)
  {
    line[j] =src[j];
    j++;
  }

  if(isNewLine)
    line[j++] = '\n';

  line[j] ='\0';

  return line;
}

char  *strJoin(char *src1, char *src2)
{
  char  *newSrc;
  int size;

  size = len(src1) + len(src2);
  newSrc = malloc(sizeof(char) * size + 1);
  if(!newSrc)
    return NULL;

  int i = 0;
  while(src1[i])
  {
    newSrc[i] = src1[i];
    i++;
  }
  while(*src2 != '\0')
  {
    newSrc[i] = *src2;
    i++;
    src2++;
  }
  newSrc[i] = '\0';
  free(src1);
  return newSrc;
}

char  *readAndStore(int fd,char *buffer, char  *stash)
{
  int readBytes;
  int flag;
  flag = 1;

  while(flag)
  {
    readBytes = read(fd,buffer,BUFFER_SIZE);
    if (readBytes <= 0)
      break;
    buffer[readBytes] = '\0';
    int i;
    i = 0;
    while(buffer[i])
    {
      if(buffer[i] == '\n')
        flag = 0;
      i++;
    }
    stash = strJoin(stash,buffer);
  }
  return stash;
}



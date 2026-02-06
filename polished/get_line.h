#ifndef GET_LINE_H
# define GET_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

char	*get_next_line(int fd);


char  *readAndStore(int fd,char *buffer, char  *stash);
char  *strJoin(char *src1, char *src2);
char  *extractLine(char *src);
char  *cleanStash(char *src);
char  *subString(char *src, int begin, int end);
int   len(char *src);

#endif


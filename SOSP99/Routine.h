#ifndef _ROUTINE_H
#define _ROUTINE_H

extern int ReadN(int fd, char *ptr, int nBytes);
extern int WriteN(register int fd, register char *ptr,
		  register int nBytes);
extern int ReadLine(register fd, register char *ptr,
		    register int maxLen);

#endif

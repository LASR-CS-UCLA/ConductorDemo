#include "INet.h"
#include "Routine.h"

int 
ReadN(int fd, char *ptr, int nBytes) {
  int nLeft, nRead;

  for (nLeft = nBytes; nLeft > 0; nLeft -= nRead, ptr += nRead) {
    nRead = read(fd, ptr, nLeft);
    /*    printf("read %d\n", nRead);*/
    if (nRead < 0) {
      ErrDump("Server:  ReadLine error");
      return(nRead);
    } else if (nRead == 0) {
      break;
    }
  }
  return (nBytes - nLeft);
}

int 
WriteN(fd, ptr, nBytes)
     register int fd;
     register char *ptr;
     register int nBytes; 
{
  int nLeft, nWritten;

  for (nLeft = nBytes; nLeft > 0; nLeft -= nWritten, ptr += nWritten) {
    nWritten = write(fd, ptr, nLeft);
    /* printf("write %d\n", nWritten);*/
    if (nWritten <= 0) {
      return(nWritten);
    }
  }
  return(nBytes - nLeft);
}

int 
ReadLine(fd, ptr, maxLen)
     register int fd;
     register char *ptr;
     register int maxLen;
{
  int n, rc;
  char c;

  for (n = 1; n < maxLen; n++) {
    if ((rc = read(fd, &c, 1)) == 1) {
      *ptr++ = c;
      if (c == '\n') {
	break;
      }
    } else if (rc == 0) {
      if (n == 1) { 
	return(0);
      } else {
	break;
      }
    } else {
      return(-1);
    }
  }
  *ptr = 0;
  return(n);
}









#include <stdio.h>

int
ErrDump(char *s) {
  fprintf(stderr, "%s\n", s);

  abort();
  exit(1);
}

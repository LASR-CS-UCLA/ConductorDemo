#include <malloc.h>
#include <sys/file.h>
#include <stdarg.h>
#include "Main.h"
#include "Util.h"

const int cMaxInt = 2147483647;

int Round(GLfloat x) {
  if (x >= 0) {
    if (x >= (int) (x + 0.5)) {
      return (int) x;
    } else {
      return ((int) x + 1);
    }
  } else {
    return((-Round(-x)));
  }
}

double GetRandomPercent() {
  return ((double) lrand48() / (double) cMaxInt);
}

int GetRandomInt(int min, int max) {
  int diff;
  
  diff = max - min;
  return ((int) (GetRandomPercent()*((double) diff) + 0.5) + min);
}

double GetRandomDouble(double min, double max) {
  double diff;
  
  diff = max - min;
  return (GetRandomPercent()*diff + min);
}

double UniformDist(double min, double max) {
  return GetRandomDouble(min, max);
}

double ExponentialDist(double mean) {
  return (-1*mean*log(GetRandomPercent()));
}

double ExponentialDistWithMax(double mean, double max) {
  double value;

  for (value = ExponentialDist(mean); 
       value > max; 
       value = ExponentialDist(mean));
  return value;
}

FILE *OpenFile(FILE *desc, char* name, char* mode) {
  if (name) {
    if ((desc = fopen(name, mode)) == NULL) {
      Error("Cannot open file \"%s\".\n", name);
    }
  }
  return (desc);
}

void *Malloc(int size) {
  void *space;

  if (!(space = malloc(size))) {
    Error("not enough memory");
  }
  return space;
}

void *Calloc(int elemSize, int n) {
  void *space;
  
  if (!(space = calloc(elemSize, n))) {
    Error("not enough memory");
  }
  return space;
}

void Error(char *fmt, ...) {
  va_list args;

  va_start(args, fmt);
  vfprintf(stdout, fmt, args);
  fprintf(stdout, "\n");
  va_end(args);

  exit(1);
}

void Warn(char *fmt, ...) {
  va_list args;

  va_start(args, fmt);
  vfprintf(stderr, fmt, args);
  fprintf(stderr, "\n");
  va_end(args);
}

void LevelPrint(int level, char *string) {
  int i;

  for (i = 0; i < level; i++) 
    printf(" ");

  printf("%s\n", string);
}

#ifndef _UTIL_H_
#define _UTIL_H_

extern const int cMaxInt;

extern int Round(GLfloat x);
extern double GetRandomPercent();
extern FILE *OpenFile(FILE *desc, char *name, char *mode);
extern void *Malloc();
extern void *Calloc();
extern void Error(char *fmt, ...);
extern void Warn(char *fmt, ...);
extern void LevelPrint(int level, char *string);

#endif /* _UTIL_H_ */


#ifndef _DBASE_H
#define _DBASE_H

#define MAX_FILE_NAME_LENGTH 50
#define N_DB_RECORD 101

typedef struct DBaseEntryTag {
  char fName[50]; 
  int fileId;
  int shape;
  int color;
  int texture;
} DBaseEntry;

extern void LoadDBase();
extern void MatchDBase(int shape, int color, int texture);

extern DBaseEntry gDBase[N_DB_RECORD];
extern int gResultList[N_DB_RECORD];

#endif

#include "Main.h"

#include "DBase.h"
#include "Util.h"

DBaseEntry gDBase[N_DB_RECORD];
int gMatch[N_DB_RECORD];
int gResultList[N_DB_RECORD];

static char sDBaseName[] = "image.summary";

void
InitDBase() {
  int i;
  
  for (i = 0; i < N_DB_RECORD; i++) {
    gDBase[i].fileId = 0;
    gDBase[i].shape = 0;
    gDBase[i].color = 0;
    gDBase[i].texture = 0;
  }
}

int
EncodeString(char *s) {
  int i;
  int sum;
  
  for (i = 0, sum = 0; s[i]; i++) {
    sum += s[i];
  }
  return sum;
}

void
MatchDBase(int shape, int color, int texture) {
  int i, j, k;

  /* assign weights for matches */
  for (i = 0; i < N_DB_RECORD; i++) {
    gMatch[i] = 0;
  }

  for (i = 0; i < N_DB_RECORD; i++) {
    if (gDBase[i].fileId != 0) {
      if (gDBase[i].shape == shape) {
	gMatch[i] += 4;
      }
      if (gDBase[i].color == color) {
	gMatch[i] += 2;
      }
      if (gDBase[i].texture == texture) {
	gMatch[i] += 1;
      }
    } else {
      gMatch[i] = 0;
    }
  }  
  
  /* sort the matches */
  for (i = 0; i < N_DB_RECORD; i++) {
    gResultList[i] = -1;
  }

  for (k = 7, j = 0; k > 3; k--) {
    for (i = 0; i < N_DB_RECORD; i++) {
      if (gMatch[i] == k) {
	gResultList[j] = i;
	j++;
      }
    }
  }
}

void
LoadDBase() {
  int i;
  FILE *fd;
  char file[MAX_FILE_NAME_LENGTH];
  char shape[20];
  char color[20];
  char texture[20];

  fd = OpenFile(fd, sDBaseName, "r");

  InitDBase();
  for (i = 0; i < N_DB_RECORD; i++) {
    if (fscanf(fd, "%s %s %s %s", gDBase[i].fName, shape, color, texture) 
	!= EOF) {
      gDBase[i].fileId = EncodeString(gDBase[i].fName);
      gDBase[i].shape = EncodeString(shape);
      gDBase[i].color = EncodeString(color);
      gDBase[i].texture = EncodeString(texture);
      /*      printf("%s %d %s %d %s %d %s %d\n", 
	     gDBase[i].fName, gDBase[i].fileId, shape, gDBase[i].shape, 
	     color, gDBase[i].color, texture, gDBase[i].texture);*/
    } else {
      break;
    } 
  }
}

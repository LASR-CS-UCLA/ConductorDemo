#ifndef _DISPLAY_H
#define _DISPLAY_H

#include "Image.h"

extern void DisplayWelcome();
extern void 
DisplayImages(int nQuery, int nSample,
	      ImageInfo *displayTable[], 
	      int imageDisplayWidth, int imageDisplayHeight, int offset);

extern int gWinX;
extern int gWinY;

extern char gServerName[];

#endif

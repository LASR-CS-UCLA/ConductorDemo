#include "Main.h"

#include "Display.h"
#include "Font.h"
#include "Image.h"

int gWinX = 400;
int gWinY = 400;

char gServerName[] = "UCLA Image DataBase";

void
DisplayWelcome() {
  char msg1[] = "Welcome to";
  char msg3[] = "press <space> to continue";
  glClear(GL_COLOR_BUFFER_BIT);

  glColor3f(1, 1, 1);
  glRasterPos2i((gWinX - strlen(msg1)*10)/2, gWinY/2 + 25);
  PrintString(msg1);

  glRasterPos2i((gWinX - strlen(gServerName)*10)/2, gWinY/2);
  PrintString(gServerName);

  glRasterPos2i((gWinX - strlen(msg3)*10)/2, 50);
  PrintString(msg3);

  glFlush();
  glutSwapBuffers();
}

void
DisplayImages(int nQuery, int nSample, 
	      ImageInfo *displayTable[], 
	      int imageDisplayWidth, int imageDisplayHeight, int offset) {
  int i, j, k;

  for (i = 0, k = 2*offset; i < 2*nQuery; i++, k = ((k + 1) % (2*nQuery))) {
    for (j = 0; j < nSample; j++) {
      glColor3f(0.5, 0.5, 0.5);
      glRecti(displayTable[i][j].boxX,
	      displayTable[i][j].boxY,
	      displayTable[i][j].boxX + imageDisplayWidth,
	      displayTable[i][j].boxY + imageDisplayHeight);

      if (displayTable[k][j].image) {
	/* This allows negative raster positions: */
	glRasterPos2i(0, 0);
	glBitmap(0, 0, 0, 0, 
		 displayTable[i][j].displayX + displayTable[k][j].offsetX, 
		 displayTable[i][j].displayY + displayTable[k][j].offsetY, 
		 NULL);
	glPixelZoom(displayTable[k][j].zoom, displayTable[k][j].zoom);
	glDrawPixels(displayTable[k][j].width, 
		     displayTable[k][j].height, 
		     displayTable[k][j].format, 
		     GL_UNSIGNED_BYTE, 
		     displayTable[k][j].image);
      }
    }
  }
}

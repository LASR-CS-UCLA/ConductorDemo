#ifndef _IMAGE_H
#define _IMAGE_H

typedef struct ImageInfoTag {
  int width;
  int height;
  GLenum format;
  GLubyte *image;

  float zoom;
  int displayX;
  int displayY;  
  int offsetX;
  int offsetY;
  int boxX;
  int boxY;
} ImageInfo;

enum {
  eQuery, eResponse
};

#endif

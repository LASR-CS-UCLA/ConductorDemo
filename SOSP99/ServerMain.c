#include "Main.h"

#include "DBase.h"
#include "Display.h"
#include "Font.h"
#include "INet.h"
#include "Image.h"
#include "String.h"
#include "ReadRGB.h"
#include "Routine.h"

/* network variables */
int sockFd;
int newSockFd[MAXLOGIN];
int loginList[MAXLOGIN];
int shutDownRequest[MAXLOGIN];
int shutDownFlag = FALSE;
int shutDownWaitFlag = TRUE;
char signOnCmd[] = "sign-on\n";
char signOffCmd[] = "sign-off\n";
char shutDownCmd[] = "shutdown\n";
char shutDownPassWord[] = "shutdown\n";

char queryCmd[] = "query\n";

/* graphics variables */
#define IMAGE "girl.rgb"
#define N_QUERY_RESPONSE_IMAGES 3
#define N_QUERY 5

static ImageInfo **gDisplayTable;
static int sImageDistX = 10;
static int sImageDistY = 10;
static int sImageDisplayWidth;
static int sImageDisplayHeight;
static char sIsWelcome = TRUE;

static int sDisplayOffset = -N_QUERY;
static int sCurrentQueryIndex = 0;
static void Reshape(int gWinX, int gWinY);

WriteToClient(int sockFd, char *line, int readVal) {
  WriteN(sockFd, "from server:>>>  ", 17);
  if (WriteN(sockFd, line, readVal) != readVal) {
    ErrDump("WriteToClient:  WriteN error");
  }		
}

static void 
Reset() {
  int i, j;

  for (i = 0; i < 2*N_QUERY; i++) {
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      if (gDisplayTable[i][j].image) {
	free(gDisplayTable[i][j].image);
      }
      gDisplayTable[i][j].image = NULL;      
    }  
  }
  Reshape(gWinX, gWinY);
}

static void 
Display(void) {
  int i, j;
  char line[MAXLINE];

  if (sIsWelcome) {
    DisplayWelcome();
    return;
  }

  glClear(GL_COLOR_BUFFER_BIT);

  if (sDisplayOffset >= 0) {
    DisplayImages(N_QUERY, N_QUERY_RESPONSE_IMAGES,
		  gDisplayTable, sImageDisplayWidth, sImageDisplayHeight,
		  sDisplayOffset);
  } else {
    DisplayImages(N_QUERY, N_QUERY_RESPONSE_IMAGES,
		  gDisplayTable, sImageDisplayWidth, sImageDisplayHeight,
		  0);    
  }

  glColor3f(1, 1, 1);
  glRasterPos2i((gWinX - strlen(gServerName)*10)/2, gWinY - 25);
  PrintString(gServerName);

  glRasterPos2i(gDisplayTable[eQuery][0].boxX, 
		gDisplayTable[eQuery][0].boxY + sImageDisplayHeight + 5);
  PrintString("Recent Queries");

  glRasterPos2i(gDisplayTable[eResponse][0].boxX, 
		gDisplayTable[eQuery][0].boxY + sImageDisplayHeight + 5);
  PrintString("Recent Matches");

  glutSwapBuffers();
}

static void 
Reshape(int width, int height) {
  int i, j;
  int imageWidth, imageHeight;
  float zoomX, zoomY;

  printf("reshape\n");
  glViewport(0, 0, width, height);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0.0, width, 0.0, height, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  gWinX = width;
  gWinY = height;
  sImageDistX = width/20;
  sImageDistY = height/20;
  sImageDisplayWidth 
    = (gWinX - sImageDistX)/(2*N_QUERY_RESPONSE_IMAGES) - sImageDistX;
  sImageDisplayHeight = (gWinY - sImageDistY - 50)/N_QUERY - sImageDistY;

  for (i = 0; i < 2*N_QUERY; i++) {
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      gDisplayTable[i][j].displayX = gDisplayTable[i][j].boxX 
	= sImageDistX 
	+ ((i % 2)*N_QUERY_RESPONSE_IMAGES + j)
	*((gWinX - sImageDistX)/(2*N_QUERY_RESPONSE_IMAGES));
      gDisplayTable[i][j].displayY = gDisplayTable[i][j].boxY 
	= sImageDistY 
	+ ((N_QUERY - 1) - i/2)*((gWinY - sImageDistY - 50)/N_QUERY);
	
      if (gDisplayTable[i][j].image) { 
	/* compute zooming and display positions */

	zoomX = (float) sImageDisplayWidth/(gDisplayTable[i][j].width);
	zoomY = (float) sImageDisplayHeight/(gDisplayTable[i][j].height);

	if (zoomX < zoomY) {
	  gDisplayTable[i][j].zoom = zoomX;
	  gDisplayTable[i][j].offsetX = 0;
	  gDisplayTable[i][j].offsetY  
	    = (int) ((sImageDisplayHeight - zoomX*gDisplayTable[i][j].height)/2);
	} else {
	  gDisplayTable[i][j].zoom = zoomY;
	  gDisplayTable[i][j].offsetX  	  
	    = (int) ((sImageDisplayWidth - zoomY*gDisplayTable[i][j].width)/2);
	  gDisplayTable[i][j].offsetY = 0;
	}

	printf("q %d i %d w %d h %d f %d z %f x %d y %d (%d %d)\n",
	       i, j, 
	       gDisplayTable[i][j].width, 
	       gDisplayTable[i][j].height, 
	       gDisplayTable[i][j].format,
	       gDisplayTable[i][j].zoom,
	       gDisplayTable[i][j].displayX,
	       gDisplayTable[i][j].displayY,
	       (int) (gDisplayTable[i][j].zoom
		      *gDisplayTable[i][j].width),
	       (int) (gDisplayTable[i][j].zoom
		      *gDisplayTable[i][j].height));
      }
    }
  }
}

static void 
Key(unsigned char key, int x, int y) {
   switch (key) {
     case ' ':
       sIsWelcome = FALSE;
       printf("<space>\n");
       break;
     case 27:  case 'q':  case 'Q':
       printf("quit\n");
       exit(0);
       break;
   }
   glutPostRedisplay();
}

static void 
SpecialKey(int key, int x, int y) {
   glutPostRedisplay();
}

static void 
Init() {
  int i, j;

  gDisplayTable = (ImageInfo **) Malloc(sizeof(int)*2*N_QUERY);
  
  for (i = 0; i < 2*N_QUERY; i++) {
    gDisplayTable[i] 
      = (ImageInfo *) Malloc(sizeof(ImageInfo)*N_QUERY_RESPONSE_IMAGES);
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      gDisplayTable[i][j].image = NULL;      
    }  
  }
  Reshape(gWinX, gWinY);

  LoadDBase();
  Reset();
}

static void 
Usage(void) {
   printf("Keys:\n");
   printf("           q  quit\n");
   printf("         esc  exit\n");
}

static void
AnswerQuery(int sockId) {
  int i, j, n;
  char sendLine[MAXLINE];
  char file[MAX_FILE_NAME_LENGTH];
  int resultCount = 0;

  /* find the possible matches */
  for (i = 0; i < N_QUERY_RESPONSE_IMAGES; i++) {
    /* load images */
    if (gDisplayTable[sCurrentQueryIndex + 1][i].image) {
      free(gDisplayTable[sCurrentQueryIndex + 1][i].image);
      gDisplayTable[sCurrentQueryIndex + 1][i].image = NULL;
    }

    if (gResultList[i] >= 0) {
      resultCount++;
      
      sprintf(file, "./Images/RGB/%s", gDBase[gResultList[i]].fName);
      gDisplayTable[sCurrentQueryIndex + 1][i].image
	= LoadRGBImage(file, 
		       &gDisplayTable[sCurrentQueryIndex + 1][i].width, 
		       &gDisplayTable[sCurrentQueryIndex + 1][i].height, 
		       &gDisplayTable[sCurrentQueryIndex + 1][i].format); 
    }
  }
  Reshape(gWinX, gWinY);

  /* transmit matching images back to client*/
  sprintf(sendLine, "result\n");

  if (WriteN(newSockFd[sockId], sendLine, strlen(sendLine)) 
      != strlen(sendLine)) {
    ErrDump("Server:  written error on socket");
  }

  sprintf(sendLine, "%d\n", resultCount);
  if (WriteN(newSockFd[sockId], sendLine, strlen(sendLine)) 
      != strlen(sendLine)) {
    ErrDump("Server:  written error on socket");
  }
  printf("result info sent\n");
  
  for (j = 0; j < resultCount; j++) {
    /* send images */
    n = 3*gDisplayTable[sCurrentQueryIndex + 1][j].width
      *gDisplayTable[sCurrentQueryIndex + 1][j].height;
    sprintf(sendLine, "%d %d %d\n", 
	    gDisplayTable[sCurrentQueryIndex + 1][j].width, 
	    gDisplayTable[sCurrentQueryIndex + 1][j].height, 
	    gDisplayTable[sCurrentQueryIndex + 1][j].format); 
    if (WriteN(newSockFd[sockId], sendLine, strlen(sendLine)) 
	!= strlen(sendLine)) {
      ErrDump("Server:  written error on socket");
    }
    printf("result %d image %d info sent %d %d %d %d\n", i, j,
	   gDisplayTable[sCurrentQueryIndex + 1][j].width, 
	   gDisplayTable[sCurrentQueryIndex + 1][j].height, 
	   gDisplayTable[sCurrentQueryIndex + 1][j].format, n);
    
    if (WriteN(newSockFd[sockId], 
	       gDisplayTable[sCurrentQueryIndex + 1][j].image, n) != n) {
      ErrDump("Server:  written error on socket");
    }
    printf("result %d image %d sent\n", i, j);
  }
}

static void
ReceiveQuery(int sockId) {
  char line[MAXLINE];
  int readVal;
  int nSample, width, height, format;
  int shape, color, texture;
  int i;
  
  readVal = ReadLine(newSockFd[sockId], line, MAXLINE);
  sscanf(line, "%d %d %d %d\n", &nSample, &shape, &color, &texture);
  printf("query info received %d %d %d %d\n", nSample, shape, color, texture);

  for (i = 0; i < nSample; i++) {
    readVal = ReadLine(newSockFd[sockId], line, MAXLINE);
    sscanf(line, "%d %d %d\n", 
	   &gDisplayTable[sCurrentQueryIndex][i].width, 
	   &gDisplayTable[sCurrentQueryIndex][i].height, 
	   &gDisplayTable[sCurrentQueryIndex][i].format);
    printf("image %d info received %d %d %d\n", i,
	   gDisplayTable[sCurrentQueryIndex][i].width, 
	   gDisplayTable[sCurrentQueryIndex][i].height, 
	   gDisplayTable[sCurrentQueryIndex][i].format);
    
    if (gDisplayTable[sCurrentQueryIndex][i].image) {
      free(gDisplayTable[sCurrentQueryIndex][i].image);
    }
    gDisplayTable[sCurrentQueryIndex][i].image
      = (GLubyte *) Malloc(sizeof(char)*3*
			   gDisplayTable[sCurrentQueryIndex][i].width*
			   gDisplayTable[sCurrentQueryIndex][i].height);

    readVal 
      = ReadN(newSockFd[sockId], 
	      gDisplayTable[sCurrentQueryIndex][i].image,
	      (3*gDisplayTable[sCurrentQueryIndex][i].width*
	       gDisplayTable[sCurrentQueryIndex][i].height));
    printf("image %d received\n", 3);
  }
  for (; i < N_QUERY_RESPONSE_IMAGES; i++) {
    if (gDisplayTable[sCurrentQueryIndex][i].image) {
      free(gDisplayTable[sCurrentQueryIndex][i].image);
    }   
    gDisplayTable[sCurrentQueryIndex][i].image = NULL;
  }
  Reshape(gWinX, gWinY);
  MatchDBase(shape, color, texture);
}

static void
Idle(void) {
  int i, n;
  int sockId;
  int maxSockFd = -1;
  char line[MAXLINE];
  int readVal;
  fd_set ready;
  struct timeval to;

  FD_ZERO(&ready);
  FD_SET(sockFd, &ready);
  for (sockId = 0, maxSockFd = sockFd; sockId < MAXLOGIN; sockId++) {
    if (newSockFd[sockId] > 0) {
      FD_SET(newSockFd[sockId], &ready);
      if (newSockFd[sockId] > maxSockFd) {
	maxSockFd = newSockFd[sockId];
      }
    }
  }

  to.tv_sec = 1; 
  to.tv_usec = 0;

  if (select(maxSockFd + 1, &ready, (fd_set *) 0, (fd_set *) 0, &to) < 0) {
    ErrDump("Server:  select");
  }

  if (FD_ISSET(sockFd, &ready)) {
    for (sockId = 0; sockId < MAXLOGIN; sockId++) {
      if (newSockFd[sockId] == -1) {
	if ((newSockFd[sockId] = accept(sockFd, (struct sockaddr *) 0, 
					(int *) 0)) < 0) {
	  ErrDump("Server:  accept error");
	}
	printf("establishing connection id--%d\n", sockId);
	sIsWelcome = FALSE;
	sprintf(line, "Welcome to UCLA Image Database!\n");
	WriteToClient(newSockFd[sockId], line, strlen(line));
	break;
      }
    }
  }
  
  for (sockId = 0; sockId < MAXLOGIN; sockId++) {
    if (newSockFd[sockId] > 0) {
      if (FD_ISSET(newSockFd[sockId], &ready)) {
	readVal = ReadLine(newSockFd[sockId], line, MAXLINE);
	if (readVal > 0) {
	  if (shutDownRequest[sockId]) {
	    if (strcmp(line, shutDownPassWord) == 0) {
	      for (i = 0; i < MAXLOGIN; i++) {
		if (newSockFd[i] >= 0) {
		  sprintf(line, "server is going down now!\n");
		  WriteToClient(newSockFd[i], line, strlen(line));
		}
	      }
	      shutDownFlag = TRUE;
	    } else {
	      sprintf(line, "wrong password\n");
	      WriteToClient(newSockFd[sockId], line, strlen(line));
	    }
	    shutDownRequest[sockId] = 0;
	    continue;
	  } else if (strcmp(line, signOnCmd) == 0) {
	    loginList[sockId] = 1;
	  } else if (strcmp(line, signOffCmd) == 0) {
	    printf("sign-off\n");
	    sprintf(line, "sign-off\n");
	    WriteToClient(newSockFd[sockId], line, strlen(line));
	    loginList[sockId] = 0;
	  } else if (strcmp(line, shutDownCmd) == 0) {
	    printf("shutdown\n");
	    sprintf(line, "password:\n");
	    WriteToClient(newSockFd[sockId], line, strlen(line));
	    shutDownRequest[sockId] = 1;	      
	    continue;
	  } else if (strcmp(line, queryCmd) == 0) {
	    ReceiveQuery(sockId);
	    AnswerQuery(sockId);
	    sCurrentQueryIndex = (sCurrentQueryIndex + 2) % (2*N_QUERY);
	    sDisplayOffset = (sDisplayOffset + 1) % N_QUERY;
	    continue;
	  }
	  if (loginList[sockId]) {
	    printf("%s", line);
	    
	    for (i = 0; i < MAXLOGIN; i++) {
	      if (loginList[i]) {
		WriteToClient(newSockFd[i], line, readVal);
	      }
	    }
	  }
	} else if (readVal == 0) {
	  printf("releasing connection id--%d\n", sockId);
	  close(newSockFd[sockId]);
	  loginList[sockId] = 0;
	  newSockFd[sockId] = -1;
	  shutDownRequest[sockId] = 0;
	}
      }
    }
  }
  if (shutDownFlag == TRUE) {
    shutDownWaitFlag = FALSE;
    for (sockId = 0; sockId < MAXLOGIN; sockId++) {
      if (newSockFd[sockId] >= 0) {
	shutDownWaitFlag = TRUE;
	break;
      } 
    }
    if (shutDownWaitFlag == FALSE) {
      close(sockFd);
      exit(0);
    }
  }
  Display();
}

int 
main(int argc, char *argv[]) {
  int sockId;
  int length;
  int port;
  struct sockaddr_in servAddr;

  /* network initializations */
  for (sockId = 0; sockId < MAXLOGIN; sockId++) {
    newSockFd[sockId] = -1;
    shutDownRequest[sockId] = loginList[sockId] = 0;
  }

  if ((sockFd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    ErrDump("Server: can't open stream socket"); /* socket open fail. */
  }

  bzero((char *) &servAddr, sizeof(servAddr));
  port = SERV_TCP_PORT;
  servAddr.sin_family = AF_INET;
  servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servAddr.sin_port = htons(port);

  if (bind(sockFd, (struct sockaddr *) &servAddr, sizeof(servAddr)) < 0) {
    ErrDump("Server:  can't bind local address");
  }

  length = sizeof(servAddr);
  if (getsockname(sockFd, (struct sockaddr *) &servAddr, &length) < 0) {
    ErrDump("Server:  getting socket name");
  }
  printf("Socket port #%d\n", ntohs(servAddr.sin_port));

  listen(sockFd, MAXLOGIN);

  /* graphics initializations */
  glutInit(&argc, argv);
  glutInitWindowPosition(0, 0);
  glutInitWindowSize(gWinX, gWinY);

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DOUBLE);
  
  glutCreateWindow(argv[0]);

  Init();
  Usage();

  MakeRasterFont();

  glutReshapeFunc(Reshape);
  glutKeyboardFunc(Key);
  glutSpecialFunc(SpecialKey);
  glutIdleFunc(Idle);
  glutDisplayFunc(Display);
  
  glutMainLoop();
  return 0;
}

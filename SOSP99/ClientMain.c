#include "Main.h"

#include "DBase.h"
#include "Display.h"
#include "Font.h"
#include "INet.h"
#include "Image.h"
#include "String.h"
#include "ReadRGB.h" 
#include "Routine.h"
#include "Util.h"

static char sIsBenchMark = FALSE;
static int sNQuery = 20;
static char sIsQuerySet = FALSE;

/* network variables */
int sockFd;
char sendLine[MAXLINE], recvLine[MAXLINE + 1];
char endString[] = "from server:>>>  server is going down now!\n";
char resultCmd[] = "result\n";

/* graphics variables */
#define N_QUERY_RESPONSE_IMAGES 3
#define N_QUERY 1

ImageInfo **gDisplayTable;

static int sImageDistX = 20;
static int sImageDistY = 20;
static int sImageDisplayWidth;
static int sImageDisplayHeight;
static char sIsWelcome = TRUE;
static int sCurrentQueryIndex = 0;
static int sCurrentDBaseEntry = -1;

static void 
Reset() {
  int i, j;

  for (i = 0; i < 2*N_QUERY; i++) {
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      if (gDisplayTable[i][j].image) {
	free(gDisplayTable[i][j].image);
	gDisplayTable[i][j].image = NULL;
      }      
    }  
  }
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

  DisplayImages(N_QUERY, N_QUERY_RESPONSE_IMAGES,
		gDisplayTable, sImageDisplayWidth, sImageDisplayHeight, 0);

  for (i = 0; i < 2*N_QUERY; i++) {
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      glColor3f(1, 1, 1);
      glRasterPos2i(gDisplayTable[i][j].boxX, gDisplayTable[i][j].boxY - 15);
      if (i % 2 == 0) {
	sprintf(line, "Sample %d", j + 1);
      } else {
	sprintf(line, "Match %d", j + 1);
      }
      PrintString(line);
    }
  } 

  glColor3f(1, 1, 1);
  glRasterPos2i((gWinX - strlen(gServerName)*10)/2, gWinY - 25);
  PrintString(gServerName);

  glColor3f(1, 1, 0);
  glRasterPos2i(25, 25);
  PrintString("C");

  glColor3f(1, 1, 1);
  glRasterPos2i(25+10, 25);
  PrintString("reate Query");

  glColor3f(1, 1, 0);
  glRasterPos2i(gWinX/2, 25);
  PrintString("S");

  glColor3f(1, 1, 1);
  glRasterPos2i(gWinX/2+10, 25);
  PrintString("end Query");

  glFlush();
  glutSwapBuffers();
}

static void 
Reshape(int width, int height) {
  int i, j;
  int imageWidth, imageHeight;
  float zoomX, zoomY;

  glViewport(0, 0, width, height);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0.0, width, 0.0, height, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  gWinX = width;
  gWinY = height;
  sImageDistX = width/20;
  sImageDistY = height/10;
  sImageDisplayWidth 
    = (gWinX - sImageDistX)/N_QUERY_RESPONSE_IMAGES - sImageDistX;
  sImageDisplayHeight = (gWinY - sImageDistY - 50)/(N_QUERY*2) - sImageDistY;

  for (i = 0; i < 2*N_QUERY; i++) {
    for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
      gDisplayTable[i][j].displayX = 	gDisplayTable[i][j].boxX 
	= sImageDistX + j*((gWinX - sImageDistX)/N_QUERY_RESPONSE_IMAGES);
      gDisplayTable[i][j].displayY = gDisplayTable[i][j].boxY 
	= sImageDistY 
	+ ((2*N_QUERY - 1) - i)*((gWinY - sImageDistY - 50)/(N_QUERY*2));
      
      gDisplayTable[i][j].displayY += 25;
      gDisplayTable[i][j].boxY += 25;
	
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
      }
    }
  }
}

static void 
Key(unsigned char key, int x, int y) {
  int i, j, n;
  char file[MAX_FILE_NAME_LENGTH];
  struct timeval tv;

  switch (key) {
    case ' ':
      sIsWelcome = FALSE;
      break;
    case 'c':  case 'C':
      /* randomly select images */
      /* do something to sCurrentDBaseEntry */
      for (i = 0; i < N_QUERY; i++) {
	/* load images */
	Reset();
	sCurrentDBaseEntry = rand() % N_DB_RECORD;
	while (gDBase[sCurrentDBaseEntry].fileId == 0) {
	  sCurrentDBaseEntry = rand() % N_DB_RECORD;
	}

	for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
	  sprintf(file, "./Images/%d/%s", j, gDBase[sCurrentDBaseEntry].fName);
	  gDisplayTable[2*i + eQuery][j].image
	    = LoadRGBImage(file, 
			   &gDisplayTable[2*i + eQuery][j].width, 
			   &gDisplayTable[2*i + eQuery][j].height, 
			   &gDisplayTable[2*i + eQuery][j].format); 
	  Reshape(gWinX, gWinY);
	  Display();
	}
      }
      sIsQuerySet = TRUE;
      break;
    case 's':  case 'S':
      /* send query information */
      if (!sIsQuerySet) {
	break;
      }
      if (sIsBenchMark) {
	gettimeofday(&tv, NULL);
	printf("send start time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
      }
      for (i = 0; i < N_QUERY; i++) {
	sprintf(sendLine, "query\n");
	if (WriteN(sockFd, sendLine, strlen(sendLine)) != strlen(sendLine)) {
	  ErrDump("Client:  written error on socket");
	}

	sprintf(sendLine, "3 %d %d %d\n", 
		gDBase[sCurrentDBaseEntry].shape,
		gDBase[sCurrentDBaseEntry].color,
		gDBase[sCurrentDBaseEntry].texture);
	if (WriteN(sockFd, sendLine, strlen(sendLine)) != strlen(sendLine)) {
	  ErrDump("Client:  written error on socket");
	}
	/*	printf("query info sent\n");*/

	for (j = 0; j < N_QUERY_RESPONSE_IMAGES; j++) {
	  /* send images */
	  n = 3*gDisplayTable[2*i + eQuery][j].width
	    *gDisplayTable[2*i + eQuery][j].height;
	  sprintf(sendLine, "%d %d %d\n", 
		  gDisplayTable[2*i + eQuery][j].width, 
		  gDisplayTable[2*i + eQuery][j].height, 
		  gDisplayTable[2*i + eQuery][j].format); 
	  if (WriteN(sockFd, sendLine, strlen(sendLine)) != strlen(sendLine)) {
	    ErrDump("Client:  written error on socket");
	  }

	  /*	  printf("query %d image %d info sent %d %d %d %d\n", i, j,
		  gDisplayTable[2*i + eQuery][j].width, 
		  gDisplayTable[2*i + eQuery][j].height, 
		  gDisplayTable[2*i + eQuery][j].format, n);*/

	  if (WriteN(sockFd, gDisplayTable[2*i + eQuery][j].image, n) != n) {
	    ErrDump("Client:  written error on socket");
	  }
	  /*	  printf("query %d image %d sent\n", i, j);*/
	}
      }
      if (sIsBenchMark) {
	gettimeofday(&tv, NULL);
	printf("send end time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
      }
      break;
    case 27:  case 'q':  case 'Q':
      close(sockFd);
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

  sImageDisplayWidth 
    = (gWinX - sImageDistX)/N_QUERY_RESPONSE_IMAGES - sImageDistX;
  sImageDisplayHeight = (gWinY - sImageDistY - 100)/(N_QUERY*2) - sImageDistY;
  LoadDBase();
  Reset();
}

static void 
Usage(void) {
  printf("Client <option> <server ip address> <port>\n");
  printf("     options:  -b for benchmarking\n");
}

static void
ReceiveResult(int sockFd) {
  int readVal;
  fd_set ready;
  struct timeval to;
  int nSample, width, height, format;
  int i;
  struct timeval tv;
  
  if (sIsBenchMark) {
    gettimeofday(&tv, NULL);
    printf("receive start time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
  }

  /* get the number of image query images */
  readVal = ReadLine(sockFd, recvLine, MAXLINE);
  sscanf(recvLine, "%d\n", &nSample);
  /*  printf("result info received %d\n", nSample);*/

  for (i = 0; i < nSample; i++) {
    readVal = ReadLine(sockFd, recvLine, MAXLINE);
    sscanf(recvLine, "%d %d %d\n", 
	   &gDisplayTable[sCurrentQueryIndex*2 + 1][i].width, 
	   &gDisplayTable[sCurrentQueryIndex*2 + 1][i].height, 
	   &gDisplayTable[sCurrentQueryIndex*2 + 1][i].format);
    /*    printf("result image %d info received %d %d %d\n", i,
	   gDisplayTable[sCurrentQueryIndex*2 + 1][i].width, 
	   gDisplayTable[sCurrentQueryIndex*2 + 1][i].height, 
	   gDisplayTable[sCurrentQueryIndex*2 + 1][i].format);*/

    gDisplayTable[sCurrentQueryIndex*2 + 1][i].image
      = (GLubyte *) Malloc(sizeof(char)*3*
			   gDisplayTable[sCurrentQueryIndex*2 + 1][i].width*
			   gDisplayTable[sCurrentQueryIndex*2 + 1][i].height);

    readVal 
      = ReadN(sockFd, 
	      gDisplayTable[sCurrentQueryIndex*2 + 1][i].image,
	      (3*gDisplayTable[sCurrentQueryIndex*2 + 1][i].width*
	       gDisplayTable[sCurrentQueryIndex*2 + 1][i].height));
    /*    printf("result image %d received\n", i);*/
    Reshape(gWinX, gWinY);
    Display();
  }
  if (sIsBenchMark) {
    gettimeofday(&tv, NULL);
    printf("receive end time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
  }
}

static void
Idle(void) {
  int n;
  fd_set ready;
  struct timeval to, tv;

  FD_ZERO(&ready);
  FD_SET(sockFd, &ready);
  FD_SET(0, &ready);
  to.tv_sec = 1;
  to.tv_usec = 0;

  if (select(sockFd + 1, &ready, (fd_set *) 0, (fd_set *) 0, &to) < 0) {
    ErrDump("Client:  select");
  }

  if (FD_ISSET(sockFd, &ready)) {
    n = ReadLine(sockFd, recvLine, MAXLINE);
    if (n < 0) {
      ErrDump("Client:  ReadLine error");
    }
    recvLine[n] = 0;
    
    if (strcmp(endString, recvLine) == 0) {
      close(sockFd);
      exit(0);
    } else if (strcmp(resultCmd, recvLine) == 0) {
      ReceiveResult(sockFd);
      if (sIsBenchMark) {
	sNQuery--;
	if (sNQuery == 0) {
	  gettimeofday(&tv, NULL);
	  printf("end time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
	  exit(0);
	} 
	Key('c', 0, 0);
	Key('s', 0, 0);
      }
    } else {
      fputs("\n<<<", stdout);
      fputs(recvLine, stdout);
    }
  }

  if (FD_ISSET(0, &ready)) {
    if (fgets(sendLine, MAXLINE, stdin) != NULL) {
      n = strlen(sendLine);
      if (WriteN(sockFd, sendLine, n) != n) {
	ErrDump("Client:  written error on socket");
      }
    }
  }
  Display();
}

int 
main(int argc, char *argv[]) {
  int n;
  int port;
  struct hostent *hostInfo;
  struct sockaddr_in servAddr;
  char str[50];
  char *hostname, *portNum;
  struct timeval tv;

  /* quick hack on parsing the input options */
  switch (argc) {
    case 4:
      hostname = argv[2];
      portNum = argv[3];
      sIsBenchMark = TRUE;
      break;
    case 3:
      hostname = argv[1];
      portNum = argv[2];
      break;
    default:
      Usage();
      exit(0);
  }

  /* network initializations */  
  if ((hostInfo = gethostbyname(hostname)) == NULL) {
    ErrDump("Client:  gethostbyname error");
  }
  port = atoi(portNum);

  bzero((char *) &servAddr, sizeof(servAddr));
  servAddr.sin_family = AF_INET;
  memcpy(&(servAddr.sin_addr.s_addr), 
         hostInfo->h_addr, hostInfo->h_length);
  servAddr.sin_port = htons(port);
  
  if ((sockFd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    ErrDump("Client:  can't open stream socket");
  }
  if (connect(sockFd, (struct sockaddr *) &servAddr, 
	      sizeof(servAddr)) < 0) {
    ErrDump("Client:  can't connect to server");
  }

  /* graphics initializations */
  glutInit(&argc, argv);
  glutInitWindowPosition(0, 0);
  glutInitWindowSize(gWinX, gWinY);

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DOUBLE);
  
  glutCreateWindow(argv[0]);

  Init();

  MakeRasterFont();

  glutReshapeFunc(Reshape);
  glutKeyboardFunc(Key);
  glutSpecialFunc(SpecialKey);
  glutIdleFunc(Idle);
  glutDisplayFunc(Display);

  if (sIsBenchMark) {
    Key(' ', 0, 0);
    Key('c', 0, 0);
    if (sIsBenchMark) {
	gettimeofday(&tv, NULL);
	printf("start time %d sec %d microseconds\n", tv.tv_sec, tv.tv_usec);
    }
    Key('s', 0, 0);
  }
  
  glutMainLoop();
  return 0;
}




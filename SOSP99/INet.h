#ifndef _INET_H
#define _INET_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERV_UDP_PORT 6940
#define SERV_TCP_PORT 6940
#define MAXLOGIN 5
#define FALSE 0
#define TRUE 1
/****************************************************
 BE CAREFUL!!!
 There might be some of your classmates running this program using
 the same port on sleet. If you encounter any problem, try change the
 port number.
****************************************************/

#define SERV_HOST_ADDR  "131.179.192.148"

char *pName;
extern int ErrDump(char *s);

#endif

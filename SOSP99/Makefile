SRCS = ClientMain.c DBase.c Display.c Font.c INet.c ReadRGB.c Routine.c \
	ServerMain.c Util.c
HDRS = DBase.h Display.h Font.h INet.h Image.h Main.h ReadRGB.h Routine.h \
	String.h Util.h

CC = gcc
INCLUDES = -I/usr/include -I/usr/src/linux-1.2.1/include/linux \
	-I/usr/local/include
CFLAGS = -g -ansi 

LIBDIR = /usr/local/lib
XLIBS = -L/usr/X11/lib -lX11 -lXmu
GL_LIBS = -L$(LIBDIR) -lglut -lMesaGLU -lMesaGL -lm $(XLIBS)
LIB_DEP = $(LIBDIR)/$(GL_LIB) $(LIBDIR)/$(GLU_LIB) $(LIBDIR)/$(GLUT_LIB)

CLIENT_EXEC = Client
SERVER_EXEC = Server
EXECUTABLES = $(CLIENT_EXEC) $(SERVER_EXEC)

CLIENT_OBJECTS = ClientMain.o DBase.o Display.o Font.o INet.o ReadRGB.o \
	Routine.o Util.o
SERVER_OBJECTS = DBase.o Display.o Font.o INet.o ReadRGB.o Routine.o \
	ServerMain.o Util.o
OBJECTS = $(CLIENT_OBJECTS) $(SERVER_OBJECTS) 

all: 	$(EXECUTABLES)

.c.o:
	$(CC) $(CFLAGS) $(INCLUDES) -c $*.c -o $*.o

$(CLIENT_EXEC): $(CLIENT_OBJECTS) $(LIB_DEP)
	$(CC) $(CFLAGS) $(CLIENT_OBJECTS) $(INCLUDES) $(GL_LIBS) -o $(CLIENT_EXEC) 

$(SERVER_EXEC): $(SERVER_OBJECTS) $(LIB_DEP)
	$(CC) $(CFLAGS) $(SERVER_OBJECTS) $(INCLUDES) $(GL_LIBS) -o $(SERVER_EXEC) 

clean:
	rm -f $(OBJECTS) $(EXECUTABLES) core *~ 

depend:
	makedepend -- $(CFLAGS) $(INCLUDES) $(SRCS) $(HDRS) --

wc:
	wc *.c *.h Makefile
# DO NOT DELETE THIS LINE -- make depend depends on it.

ClientMain.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
ClientMain.o: /usr/local/include/GL/glu.h /usr/include/math.h
ClientMain.o: /usr/include/features.h /usr/include/sys/cdefs.h
ClientMain.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
ClientMain.o: /usr/include/mathcalls.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
ClientMain.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
ClientMain.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
ClientMain.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
ClientMain.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
ClientMain.o: /usr/include/sys/types.h /usr/include/gnu/types.h
ClientMain.o: /usr/include/time.h /usr/include/endian.h
ClientMain.o: /usr/include/bytesex.h /usr/include/sys/select.h
ClientMain.o: /usr/include/selectbits.h /usr/include/stdio.h
ClientMain.o: /usr/include/libio.h /usr/include/_G_config.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
ClientMain.o: /usr/include/stdio_lim.h /usr/include/stdlib.h
ClientMain.o: /usr/include/alloca.h /usr/include/string.h
ClientMain.o: /usr/include/sys/time.h /usr/include/timebits.h DBase.h
ClientMain.o: Display.h Image.h Font.h INet.h /usr/include/arpa/inet.h
ClientMain.o: String.h ReadRGB.h Routine.h Util.h
DBase.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
DBase.o: /usr/local/include/GL/glu.h /usr/include/math.h
DBase.o: /usr/include/features.h /usr/include/sys/cdefs.h
DBase.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
DBase.o: /usr/include/mathcalls.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
DBase.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
DBase.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
DBase.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
DBase.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
DBase.o: /usr/include/sys/types.h /usr/include/gnu/types.h
DBase.o: /usr/include/time.h /usr/include/endian.h /usr/include/bytesex.h
DBase.o: /usr/include/sys/select.h /usr/include/selectbits.h
DBase.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
DBase.o: /usr/include/stdio_lim.h /usr/include/stdlib.h /usr/include/alloca.h
DBase.o: /usr/include/string.h /usr/include/sys/time.h
DBase.o: /usr/include/timebits.h DBase.h Util.h
Display.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Display.o: /usr/local/include/GL/glu.h /usr/include/math.h
Display.o: /usr/include/features.h /usr/include/sys/cdefs.h
Display.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
Display.o: /usr/include/mathcalls.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
Display.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
Display.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
Display.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
Display.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Display.o: /usr/include/sys/types.h /usr/include/gnu/types.h
Display.o: /usr/include/time.h /usr/include/endian.h /usr/include/bytesex.h
Display.o: /usr/include/sys/select.h /usr/include/selectbits.h
Display.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
Display.o: /usr/include/stdio_lim.h /usr/include/stdlib.h
Display.o: /usr/include/alloca.h /usr/include/string.h
Display.o: /usr/include/sys/time.h /usr/include/timebits.h Display.h Image.h
Display.o: Font.h
Font.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Font.o: /usr/local/include/GL/glu.h /usr/include/math.h
Font.o: /usr/include/features.h /usr/include/sys/cdefs.h
Font.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
Font.o: /usr/include/mathcalls.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
Font.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
Font.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
Font.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
Font.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Font.o: /usr/include/sys/types.h /usr/include/gnu/types.h /usr/include/time.h
Font.o: /usr/include/endian.h /usr/include/bytesex.h
Font.o: /usr/include/sys/select.h /usr/include/selectbits.h
Font.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
Font.o: /usr/include/stdio_lim.h /usr/include/stdlib.h /usr/include/alloca.h
Font.o: /usr/include/string.h /usr/include/sys/time.h /usr/include/timebits.h
INet.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/features.h
INet.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
INet.o: /usr/include/_G_config.h /usr/include/gnu/types.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
INet.o: /usr/include/stdio_lim.h
ReadRGB.o: ReadRGB.h /usr/local/include/GL/gl.h /usr/local/include/GL/glu.h
ReadRGB.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/features.h
ReadRGB.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
ReadRGB.o: /usr/include/_G_config.h /usr/include/gnu/types.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
ReadRGB.o: /usr/include/stdio_lim.h /usr/include/stdlib.h
ReadRGB.o: /usr/include/sys/types.h /usr/include/time.h /usr/include/endian.h
ReadRGB.o: /usr/include/bytesex.h /usr/include/sys/select.h
ReadRGB.o: /usr/include/selectbits.h /usr/include/alloca.h
ReadRGB.o: /usr/include/string.h
Routine.o: INet.h /usr/include/stdio.h /usr/include/libio.h
Routine.o: /usr/include/features.h /usr/include/sys/cdefs.h
Routine.o: /usr/include/gnu/stubs.h /usr/include/_G_config.h
Routine.o: /usr/include/gnu/types.h
Routine.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
Routine.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
Routine.o: /usr/include/stdio_lim.h /usr/include/sys/types.h
Routine.o: /usr/include/time.h /usr/include/endian.h /usr/include/bytesex.h
Routine.o: /usr/include/sys/select.h /usr/include/selectbits.h
Routine.o: /usr/include/sys/socket.h /usr/include/socketbits.h
Routine.o: /usr/include/sockaddrcom.h /usr/include/asm/socket.h
Routine.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
Routine.o: /usr/include/arpa/inet.h Routine.h
ServerMain.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
ServerMain.o: /usr/local/include/GL/glu.h /usr/include/math.h
ServerMain.o: /usr/include/features.h /usr/include/sys/cdefs.h
ServerMain.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
ServerMain.o: /usr/include/mathcalls.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
ServerMain.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
ServerMain.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
ServerMain.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
ServerMain.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
ServerMain.o: /usr/include/sys/types.h /usr/include/gnu/types.h
ServerMain.o: /usr/include/time.h /usr/include/endian.h
ServerMain.o: /usr/include/bytesex.h /usr/include/sys/select.h
ServerMain.o: /usr/include/selectbits.h /usr/include/stdio.h
ServerMain.o: /usr/include/libio.h /usr/include/_G_config.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
ServerMain.o: /usr/include/stdio_lim.h /usr/include/stdlib.h
ServerMain.o: /usr/include/alloca.h /usr/include/string.h
ServerMain.o: /usr/include/sys/time.h /usr/include/timebits.h DBase.h
ServerMain.o: Display.h Image.h Font.h INet.h /usr/include/arpa/inet.h
ServerMain.o: String.h ReadRGB.h Routine.h
Util.o: /usr/include/malloc.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
Util.o: /usr/include/sys/file.h /usr/include/features.h
Util.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
Util.o: /usr/include/fcntl.h /usr/include/fcntlbits.h
Util.o: /usr/include/sys/types.h /usr/include/gnu/types.h /usr/include/time.h
Util.o: /usr/include/endian.h /usr/include/bytesex.h
Util.o: /usr/include/sys/select.h /usr/include/selectbits.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h Main.h
Util.o: /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Util.o: /usr/local/include/GL/glu.h /usr/include/math.h
Util.o: /usr/include/huge_val.h /usr/include/mathcalls.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
Util.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Util.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
Util.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
Util.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Util.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
Util.o: /usr/include/stdio_lim.h /usr/include/stdlib.h /usr/include/alloca.h
Util.o: /usr/include/string.h /usr/include/sys/time.h /usr/include/timebits.h
Util.o: Util.h
Display.o: Image.h
INet.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/features.h
INet.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
INet.o: /usr/include/_G_config.h /usr/include/gnu/types.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
INet.o: /usr/include/stdio_lim.h /usr/include/sys/types.h /usr/include/time.h
INet.o: /usr/include/endian.h /usr/include/bytesex.h
INet.o: /usr/include/sys/select.h /usr/include/selectbits.h
INet.o: /usr/include/sys/socket.h /usr/include/socketbits.h
INet.o: /usr/include/sockaddrcom.h /usr/include/asm/socket.h
INet.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
INet.o: /usr/include/arpa/inet.h
Main.o: /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Main.o: /usr/local/include/GL/glu.h /usr/include/math.h
Main.o: /usr/include/features.h /usr/include/sys/cdefs.h
Main.o: /usr/include/gnu/stubs.h /usr/include/huge_val.h
Main.o: /usr/include/mathcalls.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/float.h
Main.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
Main.o: /usr/include/netinet/in.h /usr/include/sys/socket.h
Main.o: /usr/include/socketbits.h /usr/include/sockaddrcom.h
Main.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Main.o: /usr/include/sys/types.h /usr/include/gnu/types.h /usr/include/time.h
Main.o: /usr/include/endian.h /usr/include/bytesex.h
Main.o: /usr/include/sys/select.h /usr/include/selectbits.h
Main.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
Main.o: /usr/include/stdio_lim.h /usr/include/stdlib.h /usr/include/alloca.h
Main.o: /usr/include/string.h /usr/include/sys/time.h /usr/include/timebits.h
ReadRGB.o: /usr/local/include/GL/gl.h /usr/local/include/GL/glu.h
ReadRGB.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/features.h
ReadRGB.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
ReadRGB.o: /usr/include/_G_config.h /usr/include/gnu/types.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
ReadRGB.o: /usr/include/stdio_lim.h /usr/include/stdlib.h
ReadRGB.o: /usr/include/sys/types.h /usr/include/time.h /usr/include/endian.h
ReadRGB.o: /usr/include/bytesex.h /usr/include/sys/select.h
ReadRGB.o: /usr/include/selectbits.h /usr/include/alloca.h
ReadRGB.o: /usr/include/string.h
String.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/features.h
String.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
String.o: /usr/include/_G_config.h /usr/include/gnu/types.h
String.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stddef.h
String.o: /usr/lib/gcc-lib/i386-redhat-linux/2.7.2.3/include/stdarg.h
String.o: /usr/include/stdio_lim.h

SRCS = ClientMain.c DBase.c Display.c Font.c INet.c ReadRGB.c Routine.c \
	ServerMain.c Util.c
HDRS = DBase.h Display.h Font.h INet.h Image.h Main.h ReadRGB.h Routine.h \
	String.h Util.h

CC = gcc
INCLUDES = -I/usr/include -I/usr/src/linux-1.2.1/include/linux \
	-I/usr/local/include
CFLAGS = -g -ansi 

LIBDIR = /usr/local/lib
XLIBS = -L/usr/X11R6/lib -lX11 -lXmu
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
ClientMain.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
ClientMain.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
ClientMain.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
ClientMain.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
ClientMain.o: /usr/include/sys/types.h /usr/include/bits/types.h
ClientMain.o: /usr/include/time.h /usr/include/endian.h
ClientMain.o: /usr/include/bits/endian.h /usr/include/sys/select.h
ClientMain.o: /usr/include/bits/select.h /usr/include/bits/sigset.h
ClientMain.o: /usr/include/sys/sysmacros.h /usr/include/bits/sockaddr.h
ClientMain.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
ClientMain.o: /usr/include/netinet/in.h /usr/include/stdint.h
ClientMain.o: /usr/include/bits/in.h /usr/include/bits/byteswap.h
ClientMain.o: /usr/include/stdio.h
ClientMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
ClientMain.o: /usr/include/libio.h /usr/include/_G_config.h
ClientMain.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
ClientMain.o: /usr/include/alloca.h /usr/include/string.h
ClientMain.o: /usr/include/sys/time.h /usr/include/bits/time.h DBase.h
ClientMain.o: Display.h Image.h Font.h INet.h /usr/include/arpa/inet.h
ClientMain.o: String.h ReadRGB.h Routine.h Util.h
DBase.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
DBase.o: /usr/local/include/GL/glu.h /usr/include/math.h
DBase.o: /usr/include/features.h /usr/include/sys/cdefs.h
DBase.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
DBase.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
DBase.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
DBase.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
DBase.o: /usr/include/sys/types.h /usr/include/bits/types.h
DBase.o: /usr/include/time.h /usr/include/endian.h /usr/include/bits/endian.h
DBase.o: /usr/include/sys/select.h /usr/include/bits/select.h
DBase.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
DBase.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
DBase.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
DBase.o: /usr/include/stdint.h /usr/include/bits/in.h
DBase.o: /usr/include/bits/byteswap.h /usr/include/stdio.h
DBase.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
DBase.o: /usr/include/libio.h /usr/include/_G_config.h
DBase.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
DBase.o: /usr/include/alloca.h /usr/include/string.h /usr/include/sys/time.h
DBase.o: /usr/include/bits/time.h DBase.h Util.h
Display.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Display.o: /usr/local/include/GL/glu.h /usr/include/math.h
Display.o: /usr/include/features.h /usr/include/sys/cdefs.h
Display.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
Display.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
Display.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
Display.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
Display.o: /usr/include/sys/types.h /usr/include/bits/types.h
Display.o: /usr/include/time.h /usr/include/endian.h
Display.o: /usr/include/bits/endian.h /usr/include/sys/select.h
Display.o: /usr/include/bits/select.h /usr/include/bits/sigset.h
Display.o: /usr/include/sys/sysmacros.h /usr/include/bits/sockaddr.h
Display.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Display.o: /usr/include/netinet/in.h /usr/include/stdint.h
Display.o: /usr/include/bits/in.h /usr/include/bits/byteswap.h
Display.o: /usr/include/stdio.h
Display.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
Display.o: /usr/include/libio.h /usr/include/_G_config.h
Display.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
Display.o: /usr/include/alloca.h /usr/include/string.h
Display.o: /usr/include/sys/time.h /usr/include/bits/time.h Display.h Image.h
Display.o: Font.h
Font.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Font.o: /usr/local/include/GL/glu.h /usr/include/math.h
Font.o: /usr/include/features.h /usr/include/sys/cdefs.h
Font.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
Font.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
Font.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
Font.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
Font.o: /usr/include/sys/types.h /usr/include/bits/types.h
Font.o: /usr/include/time.h /usr/include/endian.h /usr/include/bits/endian.h
Font.o: /usr/include/sys/select.h /usr/include/bits/select.h
Font.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
Font.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
Font.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
Font.o: /usr/include/stdint.h /usr/include/bits/in.h
Font.o: /usr/include/bits/byteswap.h /usr/include/stdio.h
Font.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
Font.o: /usr/include/libio.h /usr/include/_G_config.h
Font.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
Font.o: /usr/include/alloca.h /usr/include/string.h /usr/include/sys/time.h
Font.o: /usr/include/bits/time.h
INet.o: /usr/include/stdio.h /usr/include/features.h /usr/include/sys/cdefs.h
INet.o: /usr/include/gnu/stubs.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
INet.o: /usr/include/bits/types.h /usr/include/libio.h
INet.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h
ReadRGB.o: ReadRGB.h /usr/local/include/GL/gl.h /usr/local/include/GL/glu.h
ReadRGB.o: /usr/include/stdio.h /usr/include/features.h
ReadRGB.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
ReadRGB.o: /usr/include/bits/types.h /usr/include/libio.h
ReadRGB.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h
ReadRGB.o: /usr/include/stdlib.h /usr/include/sys/types.h /usr/include/time.h
ReadRGB.o: /usr/include/endian.h /usr/include/bits/endian.h
ReadRGB.o: /usr/include/sys/select.h /usr/include/bits/select.h
ReadRGB.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
ReadRGB.o: /usr/include/alloca.h /usr/include/string.h
Routine.o: INet.h /usr/include/stdio.h /usr/include/features.h
Routine.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
Routine.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
Routine.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
Routine.o: /usr/include/bits/types.h /usr/include/libio.h
Routine.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h
Routine.o: /usr/include/sys/types.h /usr/include/time.h /usr/include/endian.h
Routine.o: /usr/include/bits/endian.h /usr/include/sys/select.h
Routine.o: /usr/include/bits/select.h /usr/include/bits/sigset.h
Routine.o: /usr/include/sys/sysmacros.h /usr/include/sys/socket.h
Routine.o: /usr/include/bits/socket.h /usr/include/bits/sockaddr.h
Routine.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
Routine.o: /usr/include/netinet/in.h /usr/include/stdint.h
Routine.o: /usr/include/bits/in.h /usr/include/bits/byteswap.h
Routine.o: /usr/include/arpa/inet.h Routine.h
ServerMain.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
ServerMain.o: /usr/local/include/GL/glu.h /usr/include/math.h
ServerMain.o: /usr/include/features.h /usr/include/sys/cdefs.h
ServerMain.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
ServerMain.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
ServerMain.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
ServerMain.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
ServerMain.o: /usr/include/sys/types.h /usr/include/bits/types.h
ServerMain.o: /usr/include/time.h /usr/include/endian.h
ServerMain.o: /usr/include/bits/endian.h /usr/include/sys/select.h
ServerMain.o: /usr/include/bits/select.h /usr/include/bits/sigset.h
ServerMain.o: /usr/include/sys/sysmacros.h /usr/include/bits/sockaddr.h
ServerMain.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
ServerMain.o: /usr/include/netinet/in.h /usr/include/stdint.h
ServerMain.o: /usr/include/bits/in.h /usr/include/bits/byteswap.h
ServerMain.o: /usr/include/stdio.h
ServerMain.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
ServerMain.o: /usr/include/libio.h /usr/include/_G_config.h
ServerMain.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
ServerMain.o: /usr/include/alloca.h /usr/include/string.h
ServerMain.o: /usr/include/sys/time.h /usr/include/bits/time.h DBase.h
ServerMain.o: Display.h Image.h Font.h INet.h /usr/include/arpa/inet.h
ServerMain.o: String.h ReadRGB.h Routine.h
Util.o: /usr/include/malloc.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
Util.o: /usr/include/sys/file.h /usr/include/features.h
Util.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
Util.o: /usr/include/fcntl.h /usr/include/bits/fcntl.h
Util.o: /usr/include/sys/types.h /usr/include/bits/types.h
Util.o: /usr/include/time.h /usr/include/endian.h /usr/include/bits/endian.h
Util.o: /usr/include/sys/select.h /usr/include/bits/select.h
Util.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
Util.o: Main.h /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Util.o: /usr/local/include/GL/glu.h /usr/include/math.h
Util.o: /usr/include/bits/huge_val.h /usr/include/bits/mathdef.h
Util.o: /usr/include/bits/mathcalls.h
Util.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
Util.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Util.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
Util.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
Util.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
Util.o: /usr/include/stdint.h /usr/include/bits/in.h
Util.o: /usr/include/bits/byteswap.h /usr/include/stdio.h
Util.o: /usr/include/libio.h /usr/include/_G_config.h
Util.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
Util.o: /usr/include/alloca.h /usr/include/string.h /usr/include/sys/time.h
Util.o: /usr/include/bits/time.h Util.h
Display.o: Image.h
INet.o: /usr/include/stdio.h /usr/include/features.h /usr/include/sys/cdefs.h
INet.o: /usr/include/gnu/stubs.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
INet.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
INet.o: /usr/include/bits/types.h /usr/include/libio.h
INet.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h
INet.o: /usr/include/sys/types.h /usr/include/time.h /usr/include/endian.h
INet.o: /usr/include/bits/endian.h /usr/include/sys/select.h
INet.o: /usr/include/bits/select.h /usr/include/bits/sigset.h
INet.o: /usr/include/sys/sysmacros.h /usr/include/sys/socket.h
INet.o: /usr/include/bits/socket.h /usr/include/bits/sockaddr.h
INet.o: /usr/include/asm/socket.h /usr/include/asm/sockios.h
INet.o: /usr/include/netinet/in.h /usr/include/stdint.h
INet.o: /usr/include/bits/in.h /usr/include/bits/byteswap.h
INet.o: /usr/include/arpa/inet.h
Main.o: /usr/local/include/GL/glut.h /usr/local/include/GL/gl.h
Main.o: /usr/local/include/GL/glu.h /usr/include/math.h
Main.o: /usr/include/features.h /usr/include/sys/cdefs.h
Main.o: /usr/include/gnu/stubs.h /usr/include/bits/huge_val.h
Main.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/float.h
Main.o: /usr/include/netdb.h /usr/include/rpc/netdb.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
Main.o: /usr/include/sys/socket.h /usr/include/bits/socket.h
Main.o: /usr/include/sys/types.h /usr/include/bits/types.h
Main.o: /usr/include/time.h /usr/include/endian.h /usr/include/bits/endian.h
Main.o: /usr/include/sys/select.h /usr/include/bits/select.h
Main.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
Main.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
Main.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
Main.o: /usr/include/stdint.h /usr/include/bits/in.h
Main.o: /usr/include/bits/byteswap.h /usr/include/stdio.h
Main.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
Main.o: /usr/include/libio.h /usr/include/_G_config.h
Main.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
Main.o: /usr/include/alloca.h /usr/include/string.h /usr/include/sys/time.h
Main.o: /usr/include/bits/time.h
ReadRGB.o: /usr/local/include/GL/gl.h /usr/local/include/GL/glu.h
ReadRGB.o: /usr/include/stdio.h /usr/include/features.h
ReadRGB.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
ReadRGB.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
ReadRGB.o: /usr/include/bits/types.h /usr/include/libio.h
ReadRGB.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h
ReadRGB.o: /usr/include/stdlib.h /usr/include/sys/types.h /usr/include/time.h
ReadRGB.o: /usr/include/endian.h /usr/include/bits/endian.h
ReadRGB.o: /usr/include/sys/select.h /usr/include/bits/select.h
ReadRGB.o: /usr/include/bits/sigset.h /usr/include/sys/sysmacros.h
ReadRGB.o: /usr/include/alloca.h /usr/include/string.h
String.o: /usr/include/stdio.h /usr/include/features.h
String.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
String.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stddef.h
String.o: /usr/lib/gcc-lib/i386-redhat-linux/egcs-2.91.66/include/stdarg.h
String.o: /usr/include/bits/types.h /usr/include/libio.h
String.o: /usr/include/_G_config.h /usr/include/bits/stdio_lim.h

# libconsole: talking to the console, a library programs link (with libc:
# lib's Makefile.user links it, svn r696)
C_CODE = print.c thing.c
CLEAN = libconsole.a

all: libconsole.a

LIB_NAME = libconsole

INSTALL_LIBS = libconsole.a
# console/console.h is in lib's include
INSTALL_HEADERS =

CFLAGS += -I$(STAGING)/include

include $(BUILD_HELPERS)/Makefile.common

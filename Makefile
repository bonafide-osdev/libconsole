# libcon: what programs that have consoles need
C_CODE = main.c backend.c stream.c block.c thing.c
CLEAN = libcon.a

all: libcon.a

# (svn made a shared library too, but nothing can load those yet)
LIB_NAME = libcon

INSTALL_LIBS = libcon.a

# (con/con.h is in lib)
CFLAGS += $(LIBC_CFLAGS)

include $(BUILD_HELPERS)/Makefile.common

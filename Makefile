# libcon: what programs that have consoles need
C_CODE = main.c backend.c stream.c block.c thing.c keys.c
CLEAN = libcon.a

all: libcon.a

LIB_NAME = libcon
SHARED_LIB = libcon
SHARED_DEPS = $(STAGING)/lib/libauth.so $(STAGING)/lib/libc.so

INSTALL_LIBS = libcon.a

# (con/con.h is in lib)
CFLAGS += $(LIBC_CFLAGS)

include $(BUILD_HELPERS)/Makefile.common

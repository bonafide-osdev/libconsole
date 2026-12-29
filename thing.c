//              ---- thing.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdlib.h"

#include "backend.h"

static bool close(void *c){
	return con_destroy(c);
}

static int read(void *c){
	return con_read_s(c);
}

static bool write(void *c, char data){
	return con_write_s(c, data);
}

static bool write_string(void *c, const void *data, size_t length){
	return con_writes_s(c, data, length);
}

static bool write_block(void *c, const void *data, size_t length, size_2d pos){
	return con_write_b(c, data, length, pos);
}

thing *con_to_thing(con *c){
	thing *t = malloc(sizeof(thing));
	if(t != NULL){
		*t = (thing){
			.cookie = c,
			.close = close,
			.stream_read = read,
			.stream_write = write,
			.stream_write_string = write_string,
			.block_write = write_block,
		};
	}
	return t;
}

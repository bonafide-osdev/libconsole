//              ---- block.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2006-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "stdlib.h"
#include "string.h"

#include "backend.h"

bool con_write_b(const con *c, const char *data, size_t length, size_2d pos){
	if(length > CONSOLE_MAX_OUTPUT){
		return false;
	}
	console_output *co = malloc(sizeof(console_output) + length);
	if(co == NULL){
		return false;
	}
	*co = (console_output){
		.header = { CONSOLE_OUTPUT_US, sizeof(console_output) - sizeof(console_packet) + length },
		.id = c->conid,
		.mode = console_output_block,
		.x = pos.x,
		.y = pos.y,
	};
	memcpy(co->data, data, length);
	bool ok = ipc_reply(con_cap, co, sizeof(console_output) + length, NULL, 0);
	free(co);
	return ok;
}

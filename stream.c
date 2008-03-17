//              ---- stream.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2006-2008 ScottNZ LTD, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "stdlib.h"
#include "string.h"

#include "backend.h"

bool con_writes_s(const con *c, const char *data, size_t length){
	console_output *co = malloc(sizeof(console_output) + CONSOLE_MAX_OUTPUT);
	bool ok = (co != NULL);
	while(ok && length > 0){
		const size_t part = (length < CONSOLE_MAX_OUTPUT) ? length : CONSOLE_MAX_OUTPUT;
		*co = (console_output){
			.header = { CONSOLE_OUTPUT_US, sizeof(console_output) - sizeof(console_packet) + part },
			.id = c->conid,
			.mode = console_output_stream,
		};
		memcpy(co->data, data, part);
		ok = ipc_reply(con_cap, co, sizeof(console_output) + part, NULL, 0);
		data += part;
		length -= part;
	}
	free(co);
	return ok;
}

bool con_write_s(const con *c, char data){
	return con_writes_s(c, &data, 1);
}

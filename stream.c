//              ---- stream.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2006-2008 Scott Parlane, ALL RIGHTS RESERVED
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

bool con_read_key(const con *c, con_key *key){
	console_get_input cgi = {
		.header = { CONSOLE_GET_INPUT_US, sizeof(cgi) - sizeof(console_packet) },
		.id = c->conid,
		.poll = 1,
	};
	if(!ipc_reply(con_cap, &cgi, sizeof(cgi), NULL, 0)){
		return false;
	}
	console_input ci;
	cap_id from = con_cap;
	size_t s;
	while((s = ipc_recv(&from, &ci, sizeof(ci), NULL, 0, true)) == 0){
		yield(); // (NPM's doesn't wait)
	}
	if(s != sizeof(ci) || ci.header.type != CONSOLE_GET_INPUT_US || !ci.valid){
		return false;
	}
	*key = (con_key){ .value = ci.value, .scancode = ci.scancode, .keymasks = ci.keymasks };
	return true;
}

int con_read_s(const con *c){
	con_key key;
	while(con_read_key(c, &key)){
		if((key.keymasks & CONSOLE_KP_CTRL) && ((key.value >= 'a' && key.value <= 'z') || (key.value >= 'A' && key.value <= 'Z'))){
			return key.value & 0x1F; // (ctrl-a is 1)
		}
		if(key.value < CONSOLE_KEY_DELETE){
			return key.value;
		}
	}
	return -1;
}

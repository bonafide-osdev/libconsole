//              ---- main.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2007-2008 Scott Parlane
// SPDX-License-Identifier: LGPL-3.0-only

#include "sys/os.h"
#include "stdlib.h"
#include "string.h"

#include "backend.h"

con *con_create(const char *name, size_2d size){
	const size_t length = strlen(name);
	if(!con_get_console_cap()){
		return NULL;
	}
	con *new_con = calloc(1, sizeof(con));
	console_create *cc = malloc(sizeof(console_create) + length);
	console_create_ack cca = { .id = { 0 } };
	if(new_con != NULL && cc != NULL){
		cc->header.type = CONSOLE_CREATE_US;
		cc->header.data_length = sizeof(console_create) - sizeof(console_packet) + length;
		cc->width = size.x;
		cc->height = size.y;
		const char *place = getenv(CONSOLE_PLACE);
		cc->place = (place != NULL) ? strtoull(place, NULL, 16) : 0;
		memcpy(cc->name, name, length);
		if(ipc_reply(con_cap, cc, sizeof(console_create) + length, NULL, 0)){
			cap_id from = con_cap;
			size_t s;
			while((s = ipc_recv(&from, &cca, sizeof(cca), NULL, 0, true)) == 0){
				yield(); // (NPM's doesn't wait)
			}
			if(s != sizeof(cca) || cca.header.type != CONSOLE_CREATE_US){
				cca.id.id = 0;
			}
		}
	}
	free(cc);
	if(cca.id.id == 0){
		free(new_con);
		return NULL;
	}
	new_con->conid = cca.id;
	new_con->size = (size_2d){ cca.width, cca.height };
	return new_con;
}

bool con_destroy(con *c){
	console_destroy cd = {
		.header = { CONSOLE_DESTROY_US, sizeof(cd) - sizeof(console_packet) },
		.id = c->conid,
	};
	free(c);
	return ipc_reply(con_cap, &cd, sizeof(cd), NULL, 0);
}
bool con_lock(void){
	console_packet cp = { CONSOLE_LOCK_US, 0 };
	return con_get_console_cap() && ipc_reply(con_cap, &cp, sizeof(cp), NULL, 0);
}

//              ---- backend.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "auth/auth.h"

#include "backend.h"

cap_id con_cap = { 0 };

bool con_get_console_cap(void){
	if(con_cap.id == 0){
		con_cap = auth_get_service("console");
	}
	return con_cap.id != 0;
}

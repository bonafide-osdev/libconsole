//              ---- backend.h ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2007-2008 Scott Parlane
// SPDX-License-Identifier: LGPL-3.0-only

#ifndef backend_h
#define backend_h

#include "sys/cap.h"
#include "con/con.h"

extern cap_id con_cap; // to talk to the console with (after con_get_console_cap)

#endif

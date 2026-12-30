//              ---- keys.c ----
// this source code (making up part of libcon (the user-space library for the Console engine))
// is copyright 2026 Scott Parlane
// SPDX-License-Identifier: LGPL-3.0-only

// What keys are on a US keyboard. (This is for the keyboards' drivers)

#include "ctype.h"
#include "con/keys.h"
#include "console/console.h"

static const char lower[] = "abcdefghijklmnopqrstuvwxyz1234567890\n\x1B\b\t -=[]\\\\;'`,./";
static const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!@#$%^&*()\n\x1B\b\t _+{}||:\"~<>?";
_Static_assert(sizeof(lower) - 1 == KEY_CAPS_LOCK - KEY_A && sizeof(upper) == sizeof(lower), "/ is before caps lock");

static const u8 others[] = { // (from insert)
	CONSOLE_KEY_INSERT, CONSOLE_KEY_HOME, CONSOLE_KEY_PAGE_UP, CONSOLE_KEY_DELETE, CONSOLE_KEY_END, CONSOLE_KEY_PAGE_DOWN,
	CONSOLE_KEY_RIGHT, CONSOLE_KEY_LEFT, CONSOLE_KEY_DOWN, CONSOLE_KEY_UP
};

// The number pad: these are always the same, and then from 1 it depends on num lock
static const char keypad[] = "/*-+\n1234567890.";
static const u8 keypad_keys[] = { // (without num lock)
	CONSOLE_KEY_END, CONSOLE_KEY_DOWN, CONSOLE_KEY_PAGE_DOWN, CONSOLE_KEY_LEFT, 0, CONSOLE_KEY_RIGHT, CONSOLE_KEY_HOME,
	CONSOLE_KEY_UP, CONSOLE_KEY_PAGE_UP, CONSOLE_KEY_INSERT, CONSOLE_KEY_DELETE
};
_Static_assert(KEYPAD_SLASH + sizeof(keypad) - 2 == KEYPAD_DOT, "the dot is the last");

u8 con_key_value(u8 key, u32 keymasks){
	bool shift = (keymasks & CONSOLE_KP_SHIFT) != 0;
	if(key >= KEY_A && key < KEY_CAPS_LOCK){
		const char l = lower[key - KEY_A];
		if(isalpha((unsigned char)l) && (keymasks & CONSOLE_KP_CAPS_LOCK)){ // (caps lock is only for letters)
			shift = !shift;
		}
		return shift ? upper[key - KEY_A] : l;
	}
	if(key >= KEY_F1 && key < KEY_PRINT_SCREEN){
		return CONSOLE_KEY_F1 + key - KEY_F1;
	}
	if(key >= KEY_INSERT && key < KEY_INSERT + sizeof(others)){
		return others[key - KEY_INSERT];
	}
	if(key >= KEYPAD_SLASH && key <= KEYPAD_DOT){
		const bool digits = (((keymasks & CONSOLE_KP_NUM_LOCK) != 0) != shift);
		return (key < KEYPAD_1 || digits) ? (u8)keypad[key - KEYPAD_SLASH] : keypad_keys[key - KEYPAD_1];
	}
	if(key == KEY_OTHER_BACKSLASH){
		return shift ? '|' : '\\';
	}
	return 0;
}

u32 con_key_mask(u8 key){
	static const u8 masks[] = { CONSOLE_KP_CTRL, CONSOLE_KP_SHIFT, CONSOLE_KP_ALT, CONSOLE_KP_SUPER };
	return (key >= KEY_LEFT_CTRL && key <= KEY_RIGHT_SUPER) ? masks[(key - KEY_LEFT_CTRL) % 4] : 0;
}

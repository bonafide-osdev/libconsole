// The console as a libthing thing, which stdio's stdin, stdout and stderr are
// (svn r696). Its cookie points to the console, or to NULL for the default
// one, which it then keeps (so get_default_console is called at most once:
// svn r699).
#include "console/console.h"
#include "thing/libthing_backend.h"
#include "malloc.h"
#include "string.h"

void __console_startup(void);	// (cstart.c calls it)

static size_t read(console ** cookie, void * buffer, size_t size) {
	if (!*cookie) *cookie = get_default_console();
	console * c = *cookie;
	if (!c) return 0;

	for (size_t i = 0; i < size; i++)
		((char *)buffer)[i] = (char)getchar_console(c);
	return size;
}

// print sends one message, so longer text goes in pieces
static size_t write(console ** cookie, const void * buffer, size_t size) {
	const size_t most = CONSOLE_MESSAGE_MAX - sizeof(console_print_t) - 1;

	if (!*cookie) *cookie = get_default_console();
	console * c = *cookie;
	if (!c) return 0;

	char * piece = (char *)malloc((size < most ? size : most) + 1);
	if (!piece) return 0;

	for (size_t done = 0; done < size; ) {
		size_t n = size - done < most ? size - done : most;
		memcpy(piece, (const char *)buffer + done, n);
		piece[n] = 0;
		print(c, piece);
		done += n;
	}
	free(piece);	// (svn's kept it)
	return size;
}

static thing * duplicate(console ** cookie) {
	return console_to_thing(*cookie);
}

// (svn's left the cookie)
static void close(console ** cookie) {
	free(cookie);
}

static struct thing_operations ops = {
	.read = (void *)read,
	.write = (void *)write,
	.duplicate = (void *)duplicate,
	.close = (void *)close
};

thing * console_to_thing(console * c) {
	console ** cookie = (console **)malloc(sizeof(console *));
	if (!cookie) return NULL;

	*cookie = c;
	thing * t = make_thing(thing_console, cookie);
	if (!t)
		free(cookie);
	return t;
}

console * thing_to_console(thing * t) {
	console ** cookie = get_thing_data(t, thing_console);
	if (cookie)
		return *cookie;
	else
		return NULL;
}

void __console_startup(void) {
	register_thing_type(thing_console, &ops);
}

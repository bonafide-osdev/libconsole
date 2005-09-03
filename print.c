// libconsole: talking to the console (svn r696 moved it out of libc: stdio
// writes to the console through thing.c)
#include "console/console.h"
#include "diag.h"
#include "types.h"
#include "string.h"
#include "os.h"
#include "stdarg.h"
#include "malloc.h"
#include "locks.h"
#include "io.h"

// This will need to be locked
static pid_t console_pid = INVALID_PID;
static lock con_lock = initial_lock;

pid_t get_console(void) {
	return find_ipc_threadsafe("console", &con_lock, &console_pid);
}

// Which console print and printf write to: none yet
static console default_console = { NO_CONSOLE };

console *console_create(size_2d c_size, const char *c_name){
	console_vc_create_t c_create;
	console *n_console = malloc(sizeof(console));
	c_create.console_size.x = c_size.x;
	c_create.console_size.y = c_size.y;
	size_t c_name_c = strlen(c_name);

	if (c_name_c > sizeof(c_create.name) - 1)
		c_name_c = sizeof(c_create.name) - 1;
	c_create.name_length = c_name_c;
	memcpy(c_create.name, c_name, c_name_c);
	c_create.name[c_name_c] = '\0';
	struct ipc_mesg ipc_out = { .to = get_console(), .message = CODE_console_vc_create,
		.copy_data = &c_create, .copy_length = sizeof(console_vc_create_t) };
	struct ipc_mesg ipc_in = { .copy_data = n_console, .copy_length = sizeof(console) };
	send_ipc(&ipc_out,&ipc_in);
	return n_console;
}

// The default console, and its lock (svn r698 made this thread safe, with
// get_console's lock)
static lock default_lock = initial_lock;

// Sets the default console: d_console, or with NULL, a new one if there
// isn't one yet (svn r698: NULL made a new one each time before)
bool set_default_console(console *d_console){
	if(d_console != NULL){ // they have thier own console
		grab_lock(&default_lock);
		default_console.id = d_console->id;
		release_lock(&default_lock);
		return true;
	}

	grab_lock(&default_lock);
	bool have = default_console.id != NO_CONSOLE;
	release_lock(&default_lock);
	if(have){
		return true;
	}

	// (made without the lock held: it waits for the console)
	size_2d c_size = { 80 , 25 };
	console *n_console = console_create(c_size,"");
	if(n_console == NULL || n_console->id == NO_CONSOLE){
		free(n_console);
		return false;
	}
	grab_lock(&default_lock);
	if(default_console.id == NO_CONSOLE){ // (another thread may have made one meanwhile)
		default_console.id = n_console->id;
	}
	release_lock(&default_lock);
	free(n_console);
	return true;
}

// Would hold the console for a run of prints, but the console has no such
// lock (svn r698 sent it codes 3 and 4, which it doesn't answer, so the
// caller waited for ever): they do nothing
void grab_console(void){
}

void release_console(void){
}

// Waits for a key from console c's queue
int getchar_console(console * c){
	int temp = 0;
	struct ipc_mesg ipc_out = { .to = get_console(), .message = CODE_console_get,
		.copy_data = &c->id, .copy_length = sizeof(int) };
	do
	{
		struct ipc_mesg ipc_in = { .copy_data = &temp, .copy_length = sizeof(int) };
		send_ipc(&ipc_out,&ipc_in);
	} while (!temp);
	return temp;
}

// Send a string to the console, cut to fit one message
void print(console *con, const char *string){
	size_t data_length = strlen(string);

	if (data_length > CONSOLE_MESSAGE_MAX - sizeof(console_print_t) - 1)
		data_length = CONSOLE_MESSAGE_MAX - sizeof(console_print_t) - 1;

	size_t size = sizeof(console_print_t) + data_length + 1;
	console_print_t *msg = malloc(size);
	msg->to.id = con->id;
	msg->data_length = data_length;
	memcpy(msg->data, string, data_length);
	msg->data[data_length] = '\0';

	// Send the string off to the console process
	// Make sure we don't print in the middle of another process
	// while it's between two print calls
	//grab_startup_lock();
	// (reply_ipc doesn't wait for the console)
	struct ipc_mesg ipc_out = { .to = get_console(), .message = CODE_console_print,
		.copy_data = msg, .copy_length = size };
	reply_ipc(&ipc_out);
	//release_startup_lock();

	free(msg);
}

// The default console, made the first time it's needed
console * get_default_console(void) {
	if (!set_default_console(NULL))
		return NULL;
	return &default_console;
}

#include "os.h"
#include "diag.h"
#include "types.h"
#include "io.h"

#define	LEFT_SHIFT	0x2A
#define	RIGHT_SHIFT	0x36
#define CTRL		0x1D
#define ALT		0x38
#define CAPS_LOCK	0x3A
#define NUM_LOCK	0x45
#define SCROLL_LOCK	0x46
#define	DEL		0x53

static const unsigned char l_map[] = {
	0, 0x1B,
	'1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
	'\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']',
	'\n', 0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'',
	'`', '\\', '#', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',
	0, 0, 0, ' ', 0, 
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, '\\', 0, 0 };
static const unsigned char u_map[] = { // Shifted
	0, 0x1B,
	'!', '"', '\xA3', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
	'\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}',
	'\n', 0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '@',
	'\xAC', '|', '~', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?',
	0, 0, 0, ' ', 0, 
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, '|', 0, 0 };

struct keyb_status {
	u32 shifted : 1;
	u32 ctrled : 1;
	u32 alted : 1;
	u32 numlocked : 1;
	u32 capslocked : 1;
	u32 scrolllocked : 1;
	u32 saw_break_code : 1;
};

static void reboot(void)
{
	print("Don't have a proper CAD handler yet...\n");
}

static unsigned char convert(unsigned int key)
{
	static struct keyb_status status;
	unsigned char temp;

	if(key >= 0x80) {
		status.saw_break_code = true;
		key &= 0x7F;
	}
	if(status.saw_break_code) {
		if (key == LEFT_SHIFT || key == RIGHT_SHIFT)
			status.shifted = false;
		if (key == CTRL)
			status.ctrled = false;
		if (key == ALT)
			status.alted = false;
		status.saw_break_code = false;
		return 0;
	}

	if(key == LEFT_SHIFT || key == RIGHT_SHIFT) {
		status.shifted = true;
		return 0;
	}
	if(key == CTRL) {
		status.ctrled = true;
		return 0;
	}
	if(key == ALT) {
		status.alted = true;
		return 0;
	}

	if(status.alted && status.ctrled && key == DEL) {
		reboot();
	}

	if (status.shifted)
		temp = u_map[key];
	else
		temp = l_map[key];
	return temp;
}
void send_ipc(thread_num to, u32 code, void * data, size_t size,
	void * shared_data, size_t shared_size);

void entry(void) {
	set_ipc_name("keyb");

	u32 scan_code;
	u8 temp;
	u32 code;
	
	print("keyb: ready & waiting\n");

	while(1) {
		thread_num sender;
		
		wait_for_irq(1);
		
		scan_code = inportb(0x60);
		temp = convert(scan_code);
		
		if (temp) {
			receive_ipc(&sender, &code, NULL, 0, NULL, 0);
			send_ipc(sender, 0, &temp, sizeof(temp), NULL, 0);
		}
	}
}

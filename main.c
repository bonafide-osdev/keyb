#include "os.h"
#include "diag.h"

void entry(void) {
	set_ipc_name("keyb");

	while(1) {
		wait_for_irq(1);

		// Do some keyboard handling :-)

		__asm__ volatile("pushl %eax\nmovw $0x60, %dx\ninb %dx, %al\npopl %eax");
	}
}

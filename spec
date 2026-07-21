#include "game.h"

/*
 * ROM spec file
 */
beginseg
	name "code"
	flags BOOT OBJECT
	entry boot
	stack bootStack + STACKSIZEBYTES
	include "codesegment.o"
	include "$(ROOT)/usr/lib/PR/rspboot.o"
	include "$(ROOT)/usr/lib/PR/gspF3DEX2.xbus.o"
	include "$(ROOT)/usr/lib/PR/gspF3DEX2.fifo.o"
endseg

beginseg
	name "framebuffer"
	flags OBJECT
	address 0x80100000
	include "framebuffer.o"
endseg

beginseg
	name "static"
	flags OBJECT
	number STATIC_SEGMENT
	include "static.o"
endseg

beginseg
	name "zbuffer"
	flags OBJECT
	number FRAMEBUFFER_SEGMENT
	include "zbuffer.o"
endseg

beginwave
	name "onetri"
	include "code"
	include "static"
	include "framebuffer"
	include "zbuffer"
endwave

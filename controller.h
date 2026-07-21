#include <ultra64.h>
#include "structures.h"
#include <math.h>

extern OSMesgQueue	controllerMsgQ;
extern OSMesg		controllerMsgBuf[1];

extern int initControllers(void);
extern OSContStatus     statusdata[MAXCONTROLLERS];
extern OSContPad        controllerdata[MAXCONTROLLERS];

extern int initControllers(void);
extern void ReadController(void);

extern int ControllerMode;
extern u16 lastbutton;
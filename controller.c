#include <ultra64.h>
#include "controller.h"

OSMesgQueue	controllerMsgQ;
OSMesg		controllerMsgBuf[1];

int initControllers(void);
OSContStatus     statusdata[MAXCONTROLLERS];
OSContPad        controllerdata[MAXCONTROLLERS];
OSViMode         tempOSViModeEntry;
u16 lastbutton;

int ControllerMode = 0;
extern vec3 theta;
extern vec3 camera;

int initControllers(){
    OSMesgQueue     serialMsgQ;
    OSMesg          serialMsg;
    int             i;
    u8              pattern;

    osCreateMesgQueue(&serialMsgQ, &serialMsg, 1);
    osSetEventMesg(OS_EVENT_SI, &serialMsgQ, (OSMesg)1);

    osContInit(&serialMsgQ, &pattern, &statusdata[0]);

    osCreateMesgQueue(&controllerMsgQ, &controllerMsgBuf, 1);
    osSetEventMesg(OS_EVENT_SI, &controllerMsgQ, (OSMesg)0);

    for (i = 0; i < MAXCONTROLLERS; i++) {
        if ((pattern & (1<<i)) &&
                !(statusdata[i].errno & CONT_NO_RESPONSE_ERROR))
            return i;
    }
    return -1;
}

void ReadController(void){
    static u16 button;
    static s16 stickX, stickY;      
        
    (void)osRecvMesg(&controllerMsgQ, NULL, OS_MESG_BLOCK);
    osContGetReadData(controllerdata);

    button = controllerdata[0].button;
    stickX = controllerdata[0].stick_x;
    stickY = controllerdata[0].stick_y;

    if (button & CONT_UP){
        camera.z -= 2.0f;
    }
    if (button & CONT_DOWN){
        camera.z += 2.0f;
    }
    if (button & CONT_RIGHT){
        camera.x += 2.0f;
    }
    if (button & CONT_LEFT){
        camera.x -= 2.0f;
    }
    if (button & CONT_A) {
        //chunk[1][1][1] = 1;
    }
    if (button & CONT_B) {
        /* action B */
    }
    if (button & CONT_G) {
        /* Z-trigger (gâchette arrière) */
    }
    if (button & CONT_START) {
        /* pause / menu */
    }
    /* Boutons C (C-buttons, souvent caméra/actions secondaires) */
    if (button & CONT_E) {  /* C-Up */
       theta.y += 0.5f;
    }
    if (button & CONT_D) {  /* C-Down */
        theta.y -= 0.5f;
    }
    if (button & CONT_C) {  /* C-Left */
        theta.x += 0.5f;
    }
    if (button & CONT_F) {  /* C-Right */
        theta.x -= 0.5f;
    }
    /* Gâchettes L et R */
    if (button & CONT_L) {
        /* gâchette gauche */
    }
    if (button & CONT_R) {
        /* gâchette droite */
    }
    lastbutton = button;
}
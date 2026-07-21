#include <ultra64.h>
#include <PR/ramrom.h>	/* needed for argument passing into the app */
#include <assert.h>
#include "game.h"
#include "controller.h"
#include <math.h>

extern char _codeSegmentEnd[];
extern char _staticSegmentRomStart[];
extern char _staticSegmentRomEnd[];

u64	bootStack[STACKSIZEBYTES/sizeof(u64)];//stack pour le boot

static OSThread initThread;//notre idle thread le premier thread créé et celui qui a le plus bas niveau de priorité
static OSThread gameThread;//le thread du jeu

static u64 initThreadStack[STACKSIZEBYTES/sizeof(u64)];//la taille de la stack du initThread
static u64 gameThreadStack[STACKSIZEBYTES/sizeof(u64)];//la taille du stack du gameThread

OSMesgQueue	dmaMessageQ, rdpMessageQ, retraceMessageQ, piMessageQ, viMessageQ;//les queues
OSMesg	dmaMessageBuf, rdpMessageBuf, retraceMessageBuf, viMessages[1], piMessages[DMA_QUEUE_SIZE];//les messages
OSIoMesg	dmaIOMessageBuf;	//par l'appli elle même

DynamicObject dynamicObject;

OSTask task = {
    M_GFXTASK,			/* task type */
    OS_TASK_DP_WAIT,		/* task flags */
    NULL,			/* boot ucode pointer (fill in later) */
    0,				/* boot ucode size (fill in later) */
    NULL,			/* task ucode pointer (fill in later) */
    SP_UCODE_SIZE,		/* task ucode size */
    NULL,			/* task ucode data pointer (fill in later) */
    SP_UCODE_DATA_SIZE,		/* task ucode data size */
    &dram_stack[0],		/* task dram stack pointer */
    SP_DRAM_STACK_SIZE8,	/* task dram stack size */
    &rdp_display_list_buffer[0],		/* task fifo buffer start ptr */
    &rdp_display_list_buffer[0] + RDP_DISPLAY_LIST_LEN, /* task fifo buffer end ptr */
    NULL,			/* task data pointer (fill in later) */
    0,				/* task data size (fill in later) */
    NULL,			/* task yield buffer ptr (not used here) */
    0				/* task yield buffer size (not used here) */
};//une tache pour dessiner la display list

static int drawBuffer = 0;//indique quel framebuffer parmi les 2 est entrain d'être dessiner
Gfx *displayList;//notre liste dynamic de displayList
OSPiHandle *handler;//gestionnaire du pi

//Matrice
float fov = 60.0f;//le fov
float znear = 50;//le plan le plus proche
float zfar = 8000;//le plan le plus éloigné
float ratio = (float)WIDTH / (float)HEIGHT;//le ratio entre la largeur et la hauteur 
float scale = 1.0f;//le scaling
u16 perspNorm;
int signal  = -1;

//les variables du voxel engine
int chunk[16][16][16] = {0}; //notre chunk représentant notre monde minecraft
vec3 camera = {0.0f, 0.0f, 0.0f};//la position de la caméra du jeu
vec3 theta = {0.0f, 0.0f, 0.0f};//les angles de rotations du jeu
vec3 lookAt;//vers ou la caméra regarde
    
void boot(void){//ressemble au main, la première fonction du jeu qui sera créé

    osInitialize();//initialise le hardware et le software
    handler = osCartRomInit();//Returns information regarding the hardware settings necessary when using a cartridge.
    osCreateThread(&initThread, INIT_THREAD_ID, initproc, (void*)0, (initThreadStack + STACKSIZEBYTES/sizeof(u64)), (OSPri)INIT_THREAD_PRIORITY);//maintenant on va créer le thread
    osStartThread(&initThread);//on lance l'execution du thread
}

static void initproc(void *arg){//c'est le point de départ d'execution du initThread, je dois créer et lancer le thread principal du jeu

    //creer et initialiser le pi manager thread, le pi est une interface qui permet au RCP de communiquer avec la cartouche du jeu
    osCreatePiManager((OSPri)OS_PRIORITY_PIMGR, &piMessageQ, piMessages, DMA_QUEUE_SIZE);//créer le pi manager 

    //on initialise le vidéo interface
    osCreateViManager(OS_PRIORITY_VIMGR);//onc crée le gestionnaire de video interface
    osViSetMode(&osViModeTable[OS_VI_NTSC_LAN1]);//mode standard 320x240


    osCreateThread(&gameThread, GAME_THREAD_ID, gameproc, arg, gameThreadStack + (STACKSIZEBYTES/sizeof(u64)), (OSPri)GAME_THREAD_PRIORITY);//on crée maintenant le thread principal
    osStartThread(&gameThread);//on lance le game Thread

    //le initThread doit être le thread à la plus basse priorité
    osSetThreadPri(0, 0);
    for(;;);//la boucle infini pour l'idle thread
}

static void gameproc(void *arg){//c'est le point de départ d'execution du gameThread

    OSTask *taskPointer;//pointeur vers une tache du rcp
    DynamicObject *dynamicObjectPointer;//pointeur vers une structure de type DynamicObject
    char *staticSegment;

    osCreateMesgQueue(&dmaMessageQ, &dmaMessageBuf, 1);//on initialise le dmamessageq
    osCreateMesgQueue(&rdpMessageQ, &rdpMessageBuf, 1);//on init le rdpMessage
    osSetEventMesg(OS_EVENT_DP, &rdpMessageQ, NULL);//lit un event à à message queue, si l'event se produit un message sera envoyé
    //cette intrerruption se produit lorsque le Fullsync du RDP se produit
    osCreateMesgQueue(&retraceMessageQ, &retraceMessageBuf, 1);//init le retrace
    osViSetEvent(&retraceMessageQ, NULL, 1);//envoie un mesg à retraceMessageQ lorsque le v-blank se produit

    staticSegment = _codeSegmentEnd;

    dmaIOMessageBuf.hdr.pri      = OS_MESG_PRI_NORMAL;
    dmaIOMessageBuf.hdr.retQueue = &dmaMessageQ;
    dmaIOMessageBuf.dramAddr     = staticSegment;
    dmaIOMessageBuf.devAddr      = (u32)_staticSegmentRomStart;
    dmaIOMessageBuf.size         = (u32)_staticSegmentRomEnd-(u32)_staticSegmentRomStart;

    osEPiStartDma(handler, &dmaIOMessageBuf, OS_READ);

    osRecvMesg(&dmaMessageQ, NULL, OS_MESG_BLOCK);//attend jusqu'à ce que un message soit lisible
    initControllers();//on initialise le controller
    initializeGameChunk();//on initialise le game chunk
    while(1){//la boucle principale du jeu
        taskPointer = &task;//on pointe vers la tache
        dynamicObjectPointer = &dynamicObject;//on pointe vers la structure de notre objet dynamique
        displayList = dynamicObjectPointer->displayList;//on pointe aussi vers notre displayList

        guPerspective(&dynamicObject.projection, &perspNorm, fov, ratio, znear, zfar, 1.0f);//la perpective
        guLookAt(&dynamicObject.view, 0.0f, 0.0f, 400.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);//la matrice de regard
        guRotate(&dynamicObject.rotationY, theta.y, 0.0f, 1.0f, 0.0f);
        guRotate(&dynamicObject.rotationX, theta.x, 1.0f, 0.0f, 0.0f);
        guTranslate(&dynamicObject.translation, camera.x, camera.y, camera.z);
        gSPPerspNormalize(displayList++, perspNorm);//correction

        //dire au RCP ou se trouve chaque segment
        gSPSegment(displayList++, 0, 0x0);//adresse physique segment
        gSPSegment(displayList++, STATIC_SEGMENT, OS_K0_TO_PHYSICAL(staticSegment));//on specifie le static segment
        gSPSegment(displayList++, FRAMEBUFFER_SEGMENT, OS_K0_TO_PHYSICAL(frameBuffer[drawBuffer]));//on spécifie le framebuffer segment

        gSPDisplayList(displayList++, rspinit_display_list);//j'initialise le rspdisplaylist
        gSPDisplayList(displayList++, rdpinit_display_list);//j'initialise ensuite le rdpdisplaylist
        //gSPDisplayList(displayList++, clearcfb_dl);

       
        //clear framebuffer
        gDPPipeSync(displayList++);
        gDPSetCycleType(displayList++, G_CYC_FILL);
        gDPSetColorImage(displayList++, G_IM_FMT_RGBA, G_IM_SIZ_16b, WIDTH,OS_K0_TO_PHYSICAL(frameBuffer[drawBuffer]));
        gDPSetFillColor(displayList++, GPACK_RGBA5551(64,64,255,1) << 16 | GPACK_RGBA5551(64,64,255,1)); 
        gDPPipeSync(displayList++);
        gDPFillRectangle(displayList++, 0, 0, WIDTH-1, HEIGHT-1);
        gDPPipeSync(displayList++);
        gDPSetCycleType(displayList++, G_CYC_1CYCLE);

        //clear zbuffer
        gDPPipeSync(displayList++);
        gDPSetCycleType(displayList++, G_CYC_FILL);
        gDPSetDepthImage(displayList++, OS_K0_TO_PHYSICAL(zbuffer));
        gDPSetColorImage(displayList++, G_IM_FMT_RGBA, G_IM_SIZ_16b, WIDTH, OS_K0_TO_PHYSICAL(zbuffer));
        gDPSetFillColor(displayList++, GPACK_ZDZ(G_MAXFBZ, 0) << 16 | GPACK_ZDZ(G_MAXFBZ, 0));
        gDPPipeSync(displayList++);
        gDPFillRectangle(displayList++, 0, 0, WIDTH-1, HEIGHT-1);
        gDPPipeSync(displayList++);
        gDPSetCycleType(displayList++, G_CYC_1CYCLE);
        gDPSetColorImage(displayList++, G_IM_FMT_RGBA, G_IM_SIZ_16b, WIDTH, OS_K0_TO_PHYSICAL(frameBuffer[drawBuffer]));
    
        // dans ta boucle principale, après les matrices :
        gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(dynamicObject.projection)),G_MTX_PROJECTION|G_MTX_LOAD|G_MTX_NOPUSH);
        gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(dynamicObject.view)),G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_NOPUSH);
        gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(dynamicObject.translation)),G_MTX_MODELVIEW|G_MTX_MUL|G_MTX_NOPUSH);
        gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(dynamicObject.rotationX)),G_MTX_MODELVIEW|G_MTX_MUL|G_MTX_NOPUSH);
        gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(dynamicObject.rotationY)),G_MTX_MODELVIEW|G_MTX_MUL|G_MTX_NOPUSH);
        

        gSPClearGeometryMode (displayList++, G_ZBUFFER | G_CULL_FRONT);
        gDPSetTexturePersp(displayList++, G_TP_PERSP);
        gSPSetGeometryMode (displayList++, G_SHADING_SMOOTH | G_ZBUFFER | G_CULL_FRONT | G_SHADE);
        //gSPDisplayList(displayList++, textri_dl1);
        
        displayChunck();//on dessine les cubes dans le chunck
        
        gDPFullSync(displayList++);//synchronise le RDP avec le CPU
        gSPEndDisplayList(displayList++);//on a fini de définir le display list

        //// Remplir et envoyer la tâche au RSP
        taskPointer->t.ucode_boot = (u64 *) rspbootTextStart;
	    taskPointer->t.ucode_boot_size = (u32)rspbootTextEnd - (u32)rspbootTextStart;
      
        taskPointer->t.ucode = (u64 *) gspF3DEX2_xbusTextStart;
        taskPointer->t.ucode_data = (u64 *) gspF3DEX2_xbusDataStart;
        /* initial display list: */
        taskPointer->t.data_ptr = (u64 *) dynamicObjectPointer->displayList;
        taskPointer->t.data_size = (u32)((displayList - dynamicObjectPointer->displayList) * sizeof(Gfx));

        osWritebackDCache(&dynamicObject, sizeof(dynamicObject));
	
        osSpTaskStart(taskPointer);
        
        osRecvMesg(&rdpMessageQ, NULL, OS_MESG_BLOCK);//on attend que le RDP ait fini

        osViSwapBuffer(frameBuffer[drawBuffer]);//change de frameBuffer

        if (MQ_IS_FULL(&retraceMessageQ))
            (void)osRecvMesg(&retraceMessageQ, NULL, OS_MESG_BLOCK);
        
        osRecvMesg(&retraceMessageQ, NULL, OS_MESG_BLOCK);/* Wait for Vertical retrace to finish swap buffers */
        drawBuffer ^= 1;
        /*--------------------------------*/
        osContStartReadData(&controllerMsgQ);
        ReadController();//on lit les inputs
    }
}

void initializeGameChunk(){//cette fonction permet d'initialiser et de definir le tableau de chunk
    
    chunk[0][0][0] = 1;//on place le block initial
}

void displayChunck(){//cette fonction permet de dessiner un chunck
    int i = 0, j = 0, k = 0;
    static Mtx modeling[4096]; //on crée la matrice pour la position du bloc
    int matIndex = 0;

    for(i = 0; i < 16; i++){
        for(j = 0; j < 16; j++){
            for(k = 0; k < 16; k++){
                if(chunk[i][j][k] == 0){
                    continue;
                }
                //dans le cas contraire
                gDPPipeSync(displayList++);
                guTranslate(&modeling[matIndex], i * BLOCK_SIZE, j * BLOCK_SIZE, k * BLOCK_SIZE);
                gSPMatrix(displayList++,OS_K0_TO_PHYSICAL(&(modeling[matIndex])),G_MTX_MODELVIEW|G_MTX_MUL|G_MTX_PUSH);
                gSPDisplayList(displayList++, textri_dl1);
                gSPPopMatrix(displayList++, G_MTX_MODELVIEW);
                matIndex++;
            }
        }
    }
}



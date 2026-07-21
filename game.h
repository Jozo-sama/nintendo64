#ifndef GAME_H
#define GAME_H

#define STACKSIZEBYTES 0x2000 //la taille de la stack
#define INIT_THREAD_PRIORITY 10//le niveau de priorité de l'initThread
#define GAME_THREAD_PRIORITY 10//le niveau de priorité du GameThread
#define INIT_THREAD_ID 1 //l'id du initThread
#define GAME_THREAD_ID 6 //l'id du gameThread
#define DMA_QUEUE_SIZE 200 //taille de la queue DMA
#define HEIGHT 240 //la hauteur de l'écran
#define WIDTH 320 //la largeur de l'écran
#define DYNAMIC_DISPLAY_LIST_LEN 2048 //la longeur du displaylist dynamic
#define STATIC_SEGMENT 1 //segment static
#define FRAMEBUFFER_SEGMENT 2 //segment du zbuffer
#define RDP_DISPLAY_LIST_LEN (4096 * 16)
#define GAME_ZBUFFER 	0xd0000

//les variables du voxel engine
#define CHUNK_SIZE_IN_XAXIS 16 //le nombres de blocks d'un chunk en largeur
#define CHUNK_SIZE_IN_YAXIS 384 //le nombre de blocks d'un chunk en hauteur
#define CHUNK_SIZE_IN_ZAXIS 16 //le nombre de blocks d'un chunk dans la profondeur
#define BLOCK_SIZE 128 //c'est la taille d'un bloc en largeur hauteur et profondeur

typedef struct{
    Mtx projection;//la matrice de projection
    Mtx view;//la matrice de la caméra
    Mtx lookAt;//la matrice de regard
    Mtx modeling;//matrice de modeling
    Mtx rotationX;//matrice de rotation en x
    Mtx rotationY;//matrice de rotation en Y
    Mtx translation;//matrice de translation
    Gfx displayList[DYNAMIC_DISPLAY_LIST_LEN];//
}DynamicObject;//structure des objets qui changent à chaque frame

extern DynamicObject dynamicObject;//le rendre accessible en dehors de ce fichier

extern Gfx rspinit_display_list[];//on recupère le display list d'initialisation pour le RSP depuis le staticDisplayList
extern Gfx rdpinit_display_list[];//même chose pour le RDP
extern Gfx clearcfb_dl[];//dessine un arrière plan
extern Gfx textri_dl[];
extern Gfx textri_dl1[];
extern Vtx cube_vtx[];//on rend les vertex externe pour pouvoir facilement les utiliser

extern u16 frameBuffer[][WIDTH * HEIGHT];//on recupère notre framebuffer
extern u64 dram_stack[];//on recupère notre stack de dram
extern u64 rdp_display_list_buffer[];//on recupère notre buffer de display list pour le rdp display list
extern u16 zbuffer[];//le zbuffer

extern int ActiveController;

void initproc(void *arg);
void gameproc(void *arg);
void initializeGameChunk();
void displayChunck();
#endif
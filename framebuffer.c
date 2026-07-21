//ce fichier contient le tableau de framebuffer du jeu
#include <ultra64.h>
#include "game.h"

u16 frameBuffer[2][WIDTH * HEIGHT] __attribute__((aligned(16)));//ceci est notre tableau de framebuffer
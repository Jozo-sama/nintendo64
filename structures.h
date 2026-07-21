#include <ultra64.h>

typedef struct{
    float x;
    float y;
    float z;
}vec3;//structure de vecteur à 3 dimensions de nombres flottants

typedef struct{
    int x;
    int y;
    int z;
}veci3;//structure de vecteur à 3 dimensions d'entiers

extern int chunk[16][16][16];//definissons d'un tableau extern
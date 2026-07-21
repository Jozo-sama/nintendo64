#include <ultra64.h>
#include "game.h"
#include "grass.h"
#include "dirt.h"
#include "brick.h"
#include "green.h"

static Vp viewport = {
	WIDTH*2, HEIGHT*2, G_MAXZ/2, 0,	/* scale */
	WIDTH*2, HEIGHT*2, G_MAXZ/2, 0,	/* translate */
};

Gfx rspinit_display_list[] = {
    gsSPViewport(&viewport),
    gsSPClearGeometryMode(0xffffffff),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

/* initialize the RDP state: */
Gfx rdpinit_display_list[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, WIDTH, HEIGHT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPSetBlendMask(0xff),
    gsDPSetColorDither(G_CD_BAYER),
    gsDPPipeSync(),
    gsSPEndDisplayList()
};

Gfx clearcfb_dl[] = {
    gsDPSetCycleType(G_CYC_FILL),
	gsDPSetFillColor(0xff00ffff),
	gsDPFillRectangle(0, 0, WIDTH-1, HEIGHT-1),
	gsSPEndDisplayList()
};

Vtx block_Cube_mesh_vtx_02[24] = {
    {{ {100, 100, -100},   0, {(19 << 6), (15 << 6)}, {0, 127, 0, 255} }},
    {{ {-100, 100, -100},  0, {(27 << 6), (15 << 6)}, {0, 127, 0, 255} }},
    {{ {-100, 100, 100},   0, {(27 << 6), (7  << 6)}, {0, 127, 0, 255} }},
    {{ {100, 100, 100},    0, {(19 << 6), (7  << 6)}, {0, 127, 0, 255} }},
    {{ {100, -100, 100},   0, {(11 << 6), (7  << 6)}, {0, 0, 127, 255} }},
    {{ {100, 100, 100},    0, {(19 << 6), (7  << 6)}, {0, 0, 127, 255} }},
    {{ {-100, 100, 100},   0, {(19 << 6), (0  << 6)}, {0, 0, 127, 255} }},
    {{ {-100, -100, 100},  0, {(11 << 6), (0  << 6)}, {0, 0, 127, 255} }},
    {{ {-100, -100, 100},  0, {(11 << 6), (31 << 6)}, {129, 0, 0, 255} }},
    {{ {-100, 100, 100},   0, {(19 << 6), (31 << 6)}, {129, 0, 0, 255} }},
    {{ {-100, 100, -100},  0, {(19 << 6), (23 << 6)}, {129, 0, 0, 255} }},
    {{ {-100, -100, -100}, 0, {(11 << 6), (23 << 6)}, {129, 0, 0, 255} }},
    {{ {-100, -100, -100}, 0, {(3  << 6), (15 << 6)}, {0, 129, 0, 255} }},
    {{ {100, -100, -100},  0, {(11 << 6), (15 << 6)}, {0, 129, 0, 255} }},
    {{ {100, -100, 100},   0, {(11 << 6), (7  << 6)}, {0, 129, 0, 255} }},
    {{ {-100, -100, 100},  0, {(3  << 6), (7  << 6)}, {0, 129, 0, 255} }},
    {{ {100, -100, -100},  0, {(11 << 6), (15 << 6)}, {127, 0, 0, 255} }},
    {{ {100, 100, -100},   0, {(19 << 6), (15 << 6)}, {127, 0, 0, 255} }},
    {{ {100, 100, 100},    0, {(19 << 6), (7  << 6)}, {127, 0, 0, 255} }},
    {{ {100, -100, 100},   0, {(11 << 6), (7  << 6)}, {127, 0, 0, 255} }},
    {{ {-100, -100, -100}, 0, {(11 << 6), (23 << 6)}, {0, 0, 129, 255} }},
    {{ {-100, 100, -100},  0, {(19 << 6), (23 << 6)}, {0, 0, 129, 255} }},
    {{ {100, 100, -100},   0, {(19 << 6), (15 << 6)}, {0, 0, 129, 255} }},
    {{ {100, -100, -100},  0, {(11 << 6), (15 << 6)}, {0, 0, 129, 255} }},
};

Gfx block_Cube_mesh_tri_0[] = {
	gsSPVertex(block_Cube_mesh_vtx_02 + 0, 16, 0),
	gsSP1Triangle(0, 1, 2, 0),
	gsSP1Triangle(0, 2, 3, 0),
	gsSP1Triangle(4, 5, 6, 0),
	gsSP1Triangle(4, 6, 7, 0),
	gsSP1Triangle(8, 9, 10, 0),
	gsSP1Triangle(8, 10, 11, 0),
	gsSP1Triangle(12, 13, 14, 0),
	gsSP1Triangle(12, 14, 15, 0),
	gsSPVertex(block_Cube_mesh_vtx_02 + 16, 8, 0),
	gsSP1Triangle(0, 1, 2, 0),
	gsSP1Triangle(0, 2, 3, 0),
	gsSP1Triangle(4, 5, 6, 0),
	gsSP1Triangle(4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Gfx textri_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetCombineMode(G_CC_DECALRGB, G_CC_DECALRGB),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPLoadTextureBlock(dirt, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_MIRROR, G_TX_WRAP | G_TX_MIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD),
    gsSPDisplayList(block_Cube_mesh_tri_0),
    gsSPTexture(0, 0, 0, 0, G_OFF), /* done; turn texture off */
    gsSPEndDisplayList(),
};

/*static Vtx cube_vtx[] = {
    // =========================================================================
    // FACE 1 : AVANT (Front) - Sommets 0 à 3 [Z = 64]
    // =========================================================================
    { -64,  64,  64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 0: Haut-Gauche
    {  64,  64,  64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 1: Haut-Droite
    {  64, -64,  64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 2: Bas-Droite
    { -64, -64,  64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 3: Bas-Gauche

    // =========================================================================
    // FACE 2 : ARRIÈRE (Back) - Sommets 4 à 7 [Z = -64]
    // =========================================================================
    {  64,  64, -64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 4: Haut-Gauche
    { -64,  64, -64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 5: Haut-Droite
    { -64, -64, -64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 6: Bas-Droite
    {  64, -64, -64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 7: Bas-Gauche

    // =========================================================================
    // FACE 3 : HAUT (Top) - Sommets 8 à 11 [Y = 64]
    // =========================================================================
    { -64,  64, -64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 8: Haut-Gauche
    {  64,  64, -64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 9: Haut-Droite
    {  64,  64,  64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 10: Bas-Droite
    { -64,  64,  64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 11: Bas-Gauche

    // =========================================================================
    // FACE 4 : BAS (Bottom) - Sommets 12 à 15 [Y = -64]
    // =========================================================================
    { -64, -64,  64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 12: Haut-Gauche
    {  64, -64,  64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 13: Haut-Droite
    {  64, -64, -64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 14: Bas-Droite
    { -64, -64, -64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 15: Bas-Gauche

    // =========================================================================
    // FACE 5 : GAUCHE (Left) - Sommets 16 à 19 [X = -64]
    // =========================================================================
    { -64,  64, -64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 16: Haut-Gauche
    { -64,  64,  64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 17: Haut-Droite
    { -64, -64,  64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 18: Bas-Droite
    { -64, -64, -64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 19: Bas-Gauche

    // =========================================================================
    // FACE 6 : DROITE (Right) - Sommets 20 à 23 [X = 64]
    // =========================================================================
    {  64,  64,  64, 0, ( 0 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 20: Haut-Gauche
    {  64,  64, -64, 0, (31 << 6), ( 0 << 6), 0xff, 0xff, 0xff, 0xff }, // 21: Haut-Droite
    {  64, -64, -64, 0, (31 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 22: Bas-Droite
    {  64, -64,  64, 0, ( 0 << 6), (31 << 6), 0xff, 0xff, 0xff, 0xff }, // 23: Bas-Gauche
};*/

static Vtx cube_vtx[] = {
    // =========================================================================
    // FACE 1 : AVANT (Front) - La normale pointe vers l'avant (+Z) -> [0, 0, 127]
    // =========================================================================
    { -64,  64,  64, 0, ( 0 << 6), ( 0 << 6), 0, 0, 127, 0xff }, 
    {  64,  64,  64, 0, (31 << 6), ( 0 << 6), 0, 0, 127, 0xff }, 
    {  64, -64,  64, 0, (31 << 6), (31 << 6), 0, 0, 127, 0xff }, 
    { -64, -64,  64, 0, ( 0 << 6), (31 << 6), 0, 0, 127, 0xff }, 

    // =========================================================================
    // FACE 2 : ARRIÈRE (Back) - La normale pointe vers l'arrière (-Z) -> [0, 0, -127]
    // =========================================================================
    {  64,  64, -64, 0, ( 0 << 6), ( 0 << 6), 0, 0, -127, 0xff }, 
    { -64,  64, -64, 0, (31 << 6), ( 0 << 6), 0, 0, -127, 0xff }, 
    { -64, -64, -64, 0, (31 << 6), (31 << 6), 0, 0, -127, 0xff }, 
    {  64, -64, -64, 0, ( 0 << 6), (31 << 6), 0, 0, -127, 0xff }, 

    // =========================================================================
    // FACE 3 : HAUT (Top) - La normale pointe vers le haut (+Y) -> [0, 127, 0]
    // =========================================================================
    { -64,  64, -64, 0, ( 0 << 6), ( 0 << 6), 0, 127, 0, 0xff }, 
    {  64,  64, -64, 0, (31 << 6), ( 0 << 6), 0, 127, 0, 0xff }, 
    {  64,  64,  64, 0, (31 << 6), (31 << 6), 0, 127, 0, 0xff }, 
    { -64,  64,  64, 0, ( 0 << 6), (31 << 6), 0, 127, 0, 0xff }, 

    // =========================================================================
    // FACE 4 : BAS (Bottom) - La normale pointe vers le bas (-Y) -> [0, -127, 0]
    // =========================================================================
    { -64, -64,  64, 0, ( 0 << 6), ( 0 << 6), 0, -127, 0, 0xff }, 
    {  64, -64,  64, 0, (31 << 6), ( 0 << 6), 0, -127, 0, 0xff }, 
    {  64, -64, -64, 0, (31 << 6), (31 << 6), 0, -127, 0, 0xff }, 
    { -64, -64, -64, 0, ( 0 << 6), (31 << 6), 0, -127, 0, 0xff }, 

    // =========================================================================
    // FACE 5 : GAUCHE (Left) - La normale pointe vers la gauche (-X) -> [-127, 0, 0]
    // =========================================================================
    { -64,  64, -64, 0, ( 0 << 6), ( 0 << 6), -127, 0, 0, 0xff }, 
    { -64,  64,  64, 0, (31 << 6), ( 0 << 6), -127, 0, 0, 0xff }, 
    { -64, -64,  64, 0, (31 << 6), (31 << 6), -127, 0, 0, 0xff }, 
    { -64, -64, -64, 0, ( 0 << 6), (31 << 6), -127, 0, 0, 0xff }, 

    // =========================================================================
    // FACE 6 : DROITE (Right) - La normale pointe vers la droite (+X) -> [127, 0, 0]
    // =========================================================================
    {  64,  64,  64, 0, ( 0 << 6), ( 0 << 6), 127, 0, 0, 0xff }, 
    {  64,  64, -64, 0, (31 << 6), ( 0 << 6), 127, 0, 0, 0xff }, 
    {  64, -64, -64, 0, (31 << 6), (31 << 6), 127, 0, 0, 0xff }, 
    {  64, -64,  64, 0, ( 0 << 6), (31 << 6), 127, 0, 0, 0xff }, 
};

Gfx block_Cube_mesh_tri_01[] = {
	gsSPVertex(cube_vtx + 0, 16, 0),
	gsSP1Triangle(0, 1, 2, 0),
	gsSP1Triangle(0, 2, 3, 0),
	gsSP1Triangle(4, 5, 6, 0),
	gsSP1Triangle(4, 6, 7, 0),
	gsSP1Triangle(8, 9, 10, 0),
	gsSP1Triangle(8, 10, 11, 0),
	gsSP1Triangle(12, 13, 14, 0),
	gsSP1Triangle(12, 14, 15, 0),
	gsSPVertex(cube_vtx + 16, 8, 0),
	gsSP1Triangle(0, 1, 2, 0),
	gsSP1Triangle(0, 2, 3, 0),
	gsSP1Triangle(4, 5, 6, 0),
	gsSP1Triangle(4, 6, 7, 0),
	gsSPEndDisplayList(),
};

Gfx textri_dl1[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetCombineMode(G_CC_DECALRGB, G_CC_DECALRGB),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPLoadTextureBlock(brick, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_WRAP | G_TX_MIRROR, G_TX_WRAP | G_TX_MIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD),
    gsSPDisplayList(block_Cube_mesh_tri_01),
    gsSPTexture(0, 0, 0, 0, G_OFF), /* done; turn texture off */
    gsSPEndDisplayList(),
};;


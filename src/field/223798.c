#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec223830;

typedef struct {
    Vec223830 prev;
    Vec223830 pos;
} S23B184;

typedef struct {
    u8 pad0[0x44];
    f32 x;
    f32 y;
    f32 z;
} S223830Cam;

typedef struct {
    u8 active;
    u8 pad1[7];
} S23B188;

extern void FieldHeapFree(void *);
extern S23B184 *gFldRainDrops;
extern S23B188 *gFldRainDropFlags;
extern s32 gFldRainSplashes;
extern s32 D_0023B190;
extern s32 D_0023B198;
extern s32 D_0023B19C;
extern s32 gFldRainDropCount;
extern s32 D_0023B1C8;

void FldRainFree(void) {
    if (gFldRainDropCount > 0) {
        FieldHeapFree((void *)gFldRainSplashes);
        FieldHeapFree(gFldRainDropFlags);
        FieldHeapFree(gFldRainDrops);
        gFldRainSplashes = 0;
        gFldRainDropFlags = 0;
        gFldRainDrops = 0;
        D_0023B190 = 0;
        gFldRainDropCount = 0;
        D_0023B1C8 = 0;
        D_0023B198 = 0;
        D_0023B19C = 0;
    }
}

extern f32 D_0023B1AC;
extern f32 D_0023B1A4;
extern S223830Cam *CamGet(void);
extern f32 OccRandSpread(f32);

void FldRainDropSpawn(s32 i) {
    S223830Cam *cam = CamGet();
    S23B184 *e;
    Vec223830 *pos;

    gFldRainDropFlags[i].active = 1;
    e = &gFldRainDrops[i];
    pos = &e->pos;
    e->pos.x = cam->x + OccRandSpread(D_0023B1AC);
    pos->y = cam->y + D_0023B1A4;
    pos->z = cam->z + OccRandSpread(D_0023B1AC);
    e->prev.x = e->pos.x;
    e->prev.y = pos->y;
    e->prev.z = pos->z;
}

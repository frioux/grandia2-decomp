/* score 1375 - order of the final state copy */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[4];
    f32 top;
    f32 bottom;
    f32 unkC;
    f32 density;
    f32 x;
    f32 spacing;
    f32 z;
    f32 speed;
    f32 frames;
} S2226B0;
typedef struct  {
    u8 pad0[0x44];
    f32 position[3];
} S2226B0Camera;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
} S249768;
extern s32 camField[];
extern S249768 D_00249768;
extern void *gFldRainDrops;
extern void *gFldRainDropFlags;
extern void *gFldRainSplashes;
extern s32 gFldRainDropCount;
extern f32 gFldRainSpawnHeight;
extern f32 D_0023B1A8;
extern f32 gFldRainSpread;
extern f32 D_0023B1B0;
extern f32 D_0023B1B8[3];
extern f32 D_0023B1C4;
extern s32 gFldRainSplashCount;
extern f32 D_0023B1CC;
extern s32 D_0023B1F0;
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree();
extern void FldRainDropKill(s32);
extern void FldRainSplashKill(s32);
extern S2226B0Camera *CamGet(void);

void FldRainStart(S2226B0 *obj) {
    s32 count;
    s32 drops;
    f32 value;
    f32 size;
    s32 i;
    S2226B0Camera *camera;
    if (gFldRainDropCount > 0) {
        return;
    }
    value = (obj->bottom - obj->top) / obj->spacing;
    value = __builtin_fabsf(value);
    value = (*((f32 (**)(f32)) ceilf_3Slot))(value);
    count = (s32) (*((f32 (**)(f32)) ceilf_3Slot))(value * obj->density);
    size = (obj->density * 0.2f) + 0.1f;
    D_0023B1CC = size;
    drops = (s32) (size * 32.0f);
    gFldRainDrops = FieldHeapAlloc(count * 0x18);
    gFldRainDropFlags = FieldHeapAlloc(count * 8);
    gFldRainSplashes = FieldHeapAlloc(drops << 4);
    if (((gFldRainDrops == 0) || (gFldRainDropFlags == 0)) || (gFldRainSplashes == 0)) {
        if (gFldRainSplashes != 0) {
            FieldHeapFree(gFldRainSplashes);
            gFldRainSplashes = 0;
        }
        if (gFldRainDropFlags != 0) {
            FieldHeapFree(gFldRainDropFlags);
            gFldRainDropFlags = 0;
        }
        if (gFldRainDrops != 0) {
            FieldHeapFree();
            gFldRainDrops = 0;
        }
        return;
    }
    for (i = 0; i < count; i++) {
        FldRainDropKill(i);
    }
    for (i = 0; i < drops; i++) {
        FldRainSplashKill(i);
    }
    gFldRainDropCount = count;
    D_0023B1B8[0] = obj->x;
    gFldRainSpawnHeight = obj->top;
    D_0023B1B8[1] = obj->spacing;
    do {
        D_0023B1A8 = obj->bottom;
    }
    while (0);
    gFldRainSpread = obj->unkC;
    D_0023B1B8[2] = obj->z;
    gFldRainSplashCount = drops;
    do {
        D_0023B1B0 = obj->density;
    }
    while (0);
    D_0023B1F0 = (s32) obj->frames;
    D_0023B1C4 = obj->speed;
    camera = CamGet();
    D_00249768.x = camera->position[0];
    D_00249768.y = camera->position[1];
    D_00249768.z = camera->position[2];
    D_00249768.angle = (((double) camField[0x16]) * 360.0) / 65536.0;
}

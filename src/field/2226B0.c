#include "common.h"
#include "slots.h"

typedef struct {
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
typedef struct {
    u8 pad0[0x44];
    f32 position[3];
} S2226B0Camera;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249768;
extern f32 D_00249774;
typedef struct {
    u8 pad0[0x58];
    s32 heading;
} CamField;
extern CamField camField;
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
extern void FieldHeapFree(void *);
extern void FldRainDropKill(s32);
extern void FldRainSplashKill(s32);
extern S2226B0Camera *CamGet(void);

void FldRainStart(S2226B0 *obj) {
    s32 count;
    s32 drops;
    s32 i;
    void *splashes;
    S2226B0Camera *camera;

    if (gFldRainDropCount > 0) {
        return;
    }
    count = (s32) (*(f32(**)(f32)) ceilf_3Slot)(
        (*(f32(**)(f32)) ceilf_3Slot)(__builtin_fabsf((obj->bottom - obj->top) / obj->spacing)) *
        obj->density);
    D_0023B1CC = obj->density * 0.2f + 0.1f;
    drops = D_0023B1CC * 32.0f;
    gFldRainDrops = FieldHeapAlloc(count * 0x18);
    gFldRainDropFlags = FieldHeapAlloc(count * 8);
    gFldRainSplashes = splashes = FieldHeapAlloc(drops * 16);
    if (gFldRainDrops == NULL || gFldRainDropFlags == NULL || splashes == NULL) {
        if (gFldRainSplashes != NULL) {
            FieldHeapFree(gFldRainSplashes);
            gFldRainSplashes = NULL;
        }
        if (gFldRainDropFlags != NULL) {
            FieldHeapFree(gFldRainDropFlags);
            gFldRainDropFlags = NULL;
        }
        if (gFldRainDrops != NULL) {
            FieldHeapFree(gFldRainDrops);
            gFldRainDrops = NULL;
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
    gFldRainSpawnHeight = obj->top;
    D_0023B1A8 = obj->bottom;
    gFldRainSpread = obj->unkC;
    D_0023B1B0 = obj->density;
    D_0023B1B8[0] = obj->x;
    D_0023B1B8[1] = obj->spacing;
    D_0023B1B8[2] = obj->z;
    D_0023B1C4 = obj->speed;
    D_0023B1F0 = obj->frames;
    gFldRainSplashCount = drops;
    camera = CamGet();
    D_00249768.x = camera->position[0];
    D_00249768.y = camera->position[1];
    D_00249768.z = camera->position[2];
    D_00249774 = camField.heading * 360.0 / 65536.0;
}

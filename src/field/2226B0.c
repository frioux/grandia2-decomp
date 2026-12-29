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
extern f32 gFldRainCameraYaw;
typedef struct {
    u8 pad0[0x58];
    s32 heading;
} CamField;
extern CamField camField;
extern S249768 gFldRainPrevLookAt;
extern void *gFldRainDrops;
extern void *gFldRainDropFlags;
extern void *gFldRainSplashes;
extern s32 gFldRainDropCount;
extern f32 gFldRainSpawnHeight;
extern f32 gFldRainFloorHeight;
extern f32 gFldRainSpread;
extern f32 gFldRainDropRate;
extern f32 gFldRainVelocity[3];
extern f32 gFldRainStreakLength;
extern s32 gFldRainSplashCount;
extern f32 gFldRainSplashRate;
extern s32 gFldRainSplashMode;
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
    gFldRainSplashRate = obj->density * 0.2f + 0.1f;
    drops = gFldRainSplashRate * 32.0f;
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
    gFldRainFloorHeight = obj->bottom;
    gFldRainSpread = obj->unkC;
    gFldRainDropRate = obj->density;
    gFldRainVelocity[0] = obj->x;
    gFldRainVelocity[1] = obj->spacing;
    gFldRainVelocity[2] = obj->z;
    gFldRainStreakLength = obj->speed;
    gFldRainSplashMode = obj->frames;
    gFldRainSplashCount = drops;
    camera = CamGet();
    gFldRainPrevLookAt.x = camera->position[0];
    gFldRainPrevLookAt.y = camera->position[1];
    gFldRainPrevLookAt.z = camera->position[2];
    gFldRainCameraYaw = camField.heading * 360.0 / 65536.0;
}

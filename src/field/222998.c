#include "common.h"
#include "ninja.h"
#include "slots.h"
#include "field_camera.h"

typedef struct {
    NJS_VECTOR head;
    NJS_VECTOR tail;
} RainDrop;

typedef struct {
    s8 active;
    f32 alpha;
} RainDropState;

typedef struct {
    s8 active;
    s8 frame;
    s8 tick;
    s8 period;
    NJS_VECTOR pos;
} RainSplash;

typedef struct {
    u8 pad0[0x2C];
    void *node;
    u8 pad30[2];
    u16 flags;
} RainModel;

typedef struct {
    s32 count;
    RainModel *models[1];
} RainModelTable;

extern RainModelTable *fldModelTable;
extern RainDrop *gFldRainDrops;
extern RainDropState *gFldRainDropFlags;
extern RainSplash *gFldRainSplashes;
extern f32 D_0023B190;
extern f32 D_0023B194;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainDropCount;
extern f32 D_0023B1A8;
extern f32 D_0023B1B0;
extern NJS_VECTOR D_0023B1B8;
extern f32 D_0023B1C4;
extern s32 gFldRainSplashCount;
extern f32 D_0023B1CC;
extern s32 D_0023B1D0;
extern s32 D_0023B1F0;
extern NJS_VECTOR D_00249768;
extern f32 D_00249774;
extern void *gFldRainVerts;
extern void *gFldRainTris;
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern void FldRainDropSpawn(s32);
extern void FldRainDropKill(s32);
extern void FldRainSplashSpawn(s32);
extern void FldRainSplashKill(s32);
extern void FldRainTrisGather(void *);
extern void FldRainTrisInit(void);

static inline f32 VectorLength(NJS_VECTOR *v) {
    return njSqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* moves the rain and its splashes on by a frame */
void FldRainUpdate(void) {
    FieldCamera *camera;
    RainDrop *drop;
    NJS_VECTOR *tail;
    RainSplash *splash;
    NJS_VECTOR v;
    f32 ground;
    f32 moveX, moveY, moveZ;
    f32 windX, windY, windZ;
    f32 length, scale, whole;
    s32 i, j, count;

    if (gFldRainDropCount <= 0) {
        return;
    }
    camera = CamGet();
    ground = camField.lookAt[1] + D_0023B1A8;
    moveX = D_00249768.x - camera->lookAt[0];
    moveY = D_00249768.y - camera->lookAt[1];
    moveZ = D_00249768.z - camera->lookAt[2];
    if (D_0023B1D0 == 0) {
        windX = moveX * 0.2f;
        windY = moveY * 0.2f;
        windZ = moveZ * 0.2f;
    } else {
        windZ = windX = windY = 0.0f;
    }
    if (njSqrt(windX * windX + windY * windY + windZ * windZ) > 300.0f) {
        windZ = windX = windY = 0.0f;
    }
    for (i = 0; i < gFldRainDropCount; i++) {
        if (gFldRainDropFlags[i].active) {
            drop = &gFldRainDrops[i];
            tail = &drop->tail;
            tail->x += D_0023B1B8.x;
            tail->y += D_0023B1B8.y;
            tail->z += D_0023B1B8.z;
            if (D_0023B1D0 == 1) {
                tail->x -= moveX;
                tail->y -= moveY;
                tail->z -= moveZ;
            }
            v.x = tail->x - camField.eye[0] * 0.4f;
            v.y = tail->y - camField.eye[1] * 0.8f;
            v.z = tail->z - camField.eye[2] * 0.4f;
            length = VectorLength(&v);
            if (length <= camField.dist) {
                length = length / camField.dist;
                length = 1.0f - length;
                scale = length * 4.0f + 1.0f;
                length += 1.0f;
                gFldRainDropFlags[i].alpha = length;
                length = scale;
            } else {
                length = camField.dist / length;
                gFldRainDropFlags[i].alpha = length;
            }
            v.x = D_0023B1B8.x;
            v.y = D_0023B1B8.y;
            v.z = D_0023B1B8.z;
            scale = D_0023B1C4;
            scale /= VectorLength(&v);
            drop->head.x = tail->x - D_0023B1B8.x * scale * length - windX * scale * length;
            drop->head.y = tail->y - D_0023B1B8.y * scale * length - windY * scale * length;
            drop->head.z = tail->z - D_0023B1B8.z * scale * length - windZ * scale * length;
            if (drop->head.y < ground) {
                FldRainDropKill(i);
            }
        }
    }
    D_0023B190 += D_0023B1B0;
    if (D_0023B190 >= 1.0f) {
        whole = floorf(D_0023B190);
        count = whole;
        D_0023B190 -= whole;
    } else {
        count = 0;
    }
    for (i = 0; i < gFldRainDropCount && count > 0; i++) {
        if (!gFldRainDropFlags[i].active) {
            FldRainDropSpawn(i);
            count--;
        }
    }
    D_00249768.x = camera->lookAt[0];
    D_00249768.y = camera->lookAt[1];
    D_00249768.z = camera->lookAt[2];
    D_00249774 = camera->yaw * 360.0 / 65536.0;
    if (D_0023B1F0 == 0) {
        return;
    }
    for (i = 0; i < gFldRainSplashCount; i++) {
        splash = &gFldRainSplashes[i];
        if (splash->active) {
            if (++splash->tick >= splash->period) {
                splash->tick = 0;
                if (++splash->frame >= 8) {
                    FldRainSplashKill(i);
                }
            }
        }
    }
    D_0023B194 += D_0023B1CC;
    if (D_0023B194 >= 1.0f) {
        whole = floorf(D_0023B194);
        count = whole;
        D_0023B194 -= whole;
    } else {
        count = 0;
    }
    gFldRainVerts = FieldHeapAlloc(0x3000);
    gFldRainTris = FieldHeapAlloc(0x5000);
    if (gFldRainVerts != NULL && gFldRainTris != NULL) {
        gFldRainVertexCount = 0;
        gFldRainTriCount = 0;
        for (j = 0; j < fldModelTable->count; j++) {
            if (fldModelTable->models[j]->flags & 1) {
                FldRainTrisGather(fldModelTable->models[j]->node);
            }
        }
        FldRainTrisInit();
        for (i = 0; i < gFldRainSplashCount && count > 0; i++) {
            if (!gFldRainSplashes[i].active) {
                FldRainSplashSpawn(i);
                count--;
            }
        }
    }
    if (gFldRainTris != NULL) {
        FieldHeapFree(gFldRainTris);
    }
    if (gFldRainVerts != NULL) {
        FieldHeapFree(gFldRainVerts);
    }
}

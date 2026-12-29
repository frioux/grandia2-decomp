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
extern f32 gFldRainDropAccum;
extern f32 gFldRainSplashAccum;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainDropCount;
extern f32 gFldRainFloorHeight;
extern f32 gFldRainDropRate;
extern NJS_VECTOR gFldRainVelocity;
extern f32 gFldRainStreakLength;
extern s32 gFldRainSplashCount;
extern f32 gFldRainSplashRate;
extern s32 gFldRainCameraMode;
extern s32 gFldRainSplashMode;
extern NJS_VECTOR gFldRainPrevLookAt;
extern f32 gFldRainCameraYaw;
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
    ground = camField.lookAt[1] + gFldRainFloorHeight;
    moveX = gFldRainPrevLookAt.x - camera->lookAt[0];
    moveY = gFldRainPrevLookAt.y - camera->lookAt[1];
    moveZ = gFldRainPrevLookAt.z - camera->lookAt[2];
    if (gFldRainCameraMode == 0) {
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
            tail->x += gFldRainVelocity.x;
            tail->y += gFldRainVelocity.y;
            tail->z += gFldRainVelocity.z;
            if (gFldRainCameraMode == 1) {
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
            v.x = gFldRainVelocity.x;
            v.y = gFldRainVelocity.y;
            v.z = gFldRainVelocity.z;
            scale = gFldRainStreakLength;
            scale /= VectorLength(&v);
            drop->head.x = tail->x - gFldRainVelocity.x * scale * length - windX * scale * length;
            drop->head.y = tail->y - gFldRainVelocity.y * scale * length - windY * scale * length;
            drop->head.z = tail->z - gFldRainVelocity.z * scale * length - windZ * scale * length;
            if (drop->head.y < ground) {
                FldRainDropKill(i);
            }
        }
    }
    gFldRainDropAccum += gFldRainDropRate;
    if (gFldRainDropAccum >= 1.0f) {
        whole = floorf(gFldRainDropAccum);
        count = whole;
        gFldRainDropAccum -= whole;
    } else {
        count = 0;
    }
    for (i = 0; i < gFldRainDropCount && count > 0; i++) {
        if (!gFldRainDropFlags[i].active) {
            FldRainDropSpawn(i);
            count--;
        }
    }
    gFldRainPrevLookAt.x = camera->lookAt[0];
    gFldRainPrevLookAt.y = camera->lookAt[1];
    gFldRainPrevLookAt.z = camera->lookAt[2];
    gFldRainCameraYaw = camera->yaw * 360.0 / 65536.0;
    if (gFldRainSplashMode == 0) {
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
    gFldRainSplashAccum += gFldRainSplashRate;
    if (gFldRainSplashAccum >= 1.0f) {
        whole = floorf(gFldRainSplashAccum);
        count = whole;
        gFldRainSplashAccum -= whole;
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

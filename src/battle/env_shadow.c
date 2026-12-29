/* The ground shadows. */
#include "common.h"
#include "battle.h"
#include "btl_actor.h"

#define njDrawTexture3DExStart (*(void (**)(s32))njDrawTexture3DExStartSlot)
#define njDrawTexture3DExSetData ((void (*)(ShadowVertex *, s32)) * (s32 *)njDrawTexture3DExSetDataSlot)
#define njDrawTexture3DExEnd (*(void (**)(void))njDrawTexture3DExEndSlot)
#define SHADOW_HEIGHT 300.0f
#define SHADOW_AXES(dir)                                                                                               \
    t = dir.y;                                                                                                         \
    if (t <= -0.999f) {                                                                                                \
        alongZ = 1.0f;                                                                                                 \
        acrossZ = 0.0f;                                                                                                \
        alongX = 0.0f;                                                                                                 \
        alongY = 0.0f;                                                                                                 \
        acrossX = 1.0f;                                                                                                \
    } else {                                                                                                           \
        alongY = -njSqrt(1.0f - t * t);                                                                                \
        t = dir.y;                                                                                                     \
        alongZ = fabsf(t);                                                                                             \
        dir.y = 0.0f;                                                                                                  \
        njUnitVector(&dir);                                                                                            \
        t = dir.x;                                                                                                     \
        alongX = alongZ * t;                                                                                           \
        acrossZ = -t;                                                                                                  \
        alongZ *= dir.z;                                                                                               \
        acrossX = dir.z;                                                                                               \
    }
#define SHADOW_CORNERS(verts)                                                                                          \
    verts[0].u = verts[0].v = verts[1].u = verts[2].v = 0.0f;                                                          \
    verts[0].colour = envStageParam.shadowColour[0] + envStageParam.shadowColour[1] + envStageParam.shadowColour[2];   \
    verts[1].v = verts[2].u = verts[3].u = verts[3].v = 1.0f;
#define SHADOW_PARTS(verts)                                                                                            \
    while (part != NULL) {                                                                                             \
        f32 radius;                                                                                                    \
        part++;                                                                                                        \
        radius = part->radius;                                                                                         \
        verts[0].colour &= 0xFFFFFF;                                                                                   \
        if (radius <= 0.0f || SHADOW_HEIGHT < part->y || part->y < 0.0f) {                                             \
            if (radius < 0.0f) {                                                                                       \
                part = NULL;                                                                                           \
            }                                                                                                          \
        } else {                                                                                                       \
            f32 height;                                                                                                \
            verts[0].colour += (u32)((f32)envStageParam.shadowAlpha * unit->fade *                                     \
                                     (height = SHADOW_HEIGHT - part->y) * 0.0033333334f) &                             \
                               0xFF000000;                                                                             \
            verts[3].colour = verts[0].colour;                                                                         \
            verts[2].colour = verts[0].colour;                                                                         \
            verts[1].colour = verts[0].colour;                                                                         \
            radius *= 2.0f - height * 0.0033333334f;                                                                   \
            verts[0].x = part->x - radius * alongX;                                                                    \
            verts[3].x = part->x + radius * alongX;                                                                    \
            verts[1].x = part->x - radius * acrossX;                                                                   \
            verts[2].x = part->x + radius * acrossX;                                                                   \
            verts[0].z = part->z - radius * alongZ;                                                                    \
            verts[3].z = part->z + radius * alongZ;                                                                    \
            verts[1].z = part->z - radius * acrossZ;                                                                   \
            verts[2].z = part->z + radius * acrossZ;                                                                   \
            verts[1].y = verts[2].y = part->y;                                                                         \
            verts[0].y = part->y + radius * alongY;                                                                    \
            verts[3].y = part->y - radius * alongY;                                                                    \
            njDrawTexture3DExSetData(verts, 4);                                                                        \
        }                                                                                                              \
    }

typedef struct {
    s32 unk0[11];
} Rec2Cb;

typedef struct {
    f32 x, y, z, u, v;
    u32 colour;
} ShadowVertex;

typedef struct {
    f32 x, y, z, radius;
} PartSphere;

typedef struct {
    u8 pad0[0x3C];
    u32 shadowAlpha;     /* +0x3C */
    s32 shadowColour[3]; /* +0x40 */
} ShadowStage;

typedef struct {
    u8 pad0[0x3C];
    Vec3f direction; /* +0x3C */
} ShadowLight;

extern f32 envShadowLightBlend;
extern f32 *envShadowLightPosition;
extern Rec2Cb btlPointLightPositions[];
extern u8 btlFlareTexList[];
extern f32 envShadowMatrix[];
extern ShadowLight btlLight;
extern ShadowStage envStageParam;
extern f32 fabsf(f32);
extern PartSphere *UnitPartPosition(s32, s32);

void EnvShadowInit(void) {
    envShadowLightBlend = 0;
    envShadowLightPosition = 0;
}

void EnvShadowRelease(void) {
}

void EnvShadowSetLightSource(s32 value) {
    envShadowLightPosition = value;
}

void EnvShadowSetLightSlot(s32 i) {
    if (i < 0) {
        i = 0;
    }
    envShadowLightPosition = (f32 *)&btlPointLightPositions[i];
}

void EnvShadowSetLightBlend(f32 value) {
    if (value < 0.0f) {
        envShadowLightBlend = 0.0f;
    } else if (1.0f <= value) {
        envShadowLightBlend = 1.0f;
    } else {
        envShadowLightBlend = value;
    }
}

/* The shadows under the units: from the stage's light, or from a direction
 * blended for each unit between that and a light's position. */
void EnvShadowDraw(void) {
    njSetTexture(btlFlareTexList);
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    if (envShadowLightBlend == 0.0f) {
        /* the inner blocks let both halves use the same stack */
        {
            Vec3f dir;
            ShadowVertex verts[4];
            Actor *unit;
            s32 i;
            f32 acrossX, acrossZ, alongX, alongY, alongZ, t;

            njPushMatrixEx();
            njMultiMatrix(0, envShadowMatrix);
            dir = btlLight.direction;
            njUnitVector(&dir);
            SHADOW_AXES(dir)
            SHADOW_CORNERS(verts)
            for (i = 0, unit = btlUnits; i < BATTLE_UNITS; i++, unit++) {
                if (unit->life >= 2 && (unit->visible & 4) && 0.0f < unit->fade && (unit->visible & 1)) {
                    PartSphere *part = UnitPartPosition(i, 0);

                    SHADOW_PARTS(verts)
                }
            }
            njPopMatrixEx();
        }
    } else {
        {
            ShadowVertex verts[4];
            Vec3f dir;
            Actor *unit;
            s32 i;

            SHADOW_CORNERS(verts)
            for (i = 0, unit = btlUnits; i < BATTLE_UNITS; i++, unit++) {
                if (unit->life >= 2 && (unit->visible & 4) && 0.0f < unit->fade && (unit->visible & 1)) {
                    PartSphere *part = UnitPartPosition(i, 0);
                    f32 *light = envShadowLightPosition;
                    f32 acrossX, acrossZ, alongX, alongY, alongZ, t;

                    dir.x = unit->position.x - *light++;
                    dir.y = unit->position.y - *light++;
                    dir.z = unit->position.z - *light;
                    njUnitVector(&dir);
                    dir.x = (dir.x - btlLight.direction.x) * envShadowLightBlend + btlLight.direction.x;
                    dir.z = (dir.z - btlLight.direction.z) * envShadowLightBlend + btlLight.direction.z;
                    dir.y = (dir.y - btlLight.direction.y) * envShadowLightBlend + btlLight.direction.y;
                    envShadowMatrix[4] = -dir.x / dir.y;
                    envShadowMatrix[6] = -dir.z / dir.y;
                    njUnitVector(&dir);
                    SHADOW_AXES(dir)
                    njPushMatrixEx();
                    njMultiMatrix(0, envShadowMatrix);
                    SHADOW_PARTS(verts)
                    njPopMatrixEx();
                }
            }
            envShadowMatrix[4] = -btlLight.direction.x / btlLight.direction.y;
            envShadowMatrix[6] = -btlLight.direction.z / btlLight.direction.y;
        }
    }
    njDrawTexture3DExEnd();
}

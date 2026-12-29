#include "common.h"
#include "slots.h"

/* Parked: score 3929. The shadow quads under the units; float registers and the stack of the two branches. */

typedef struct {
    f32 x, y, z;
} Vec00125100;

typedef struct {
    f32 x, y, z, u, v;
    u32 colour;
} Vertex00125100;

typedef struct {
    f32 x, y, z, radius;
} Part00125100;

typedef struct {
    u8 pad0[8];
    s32 flags;                  /* +0x8 */
    f32 shade;                  /* +0xC */
    u8 pad10[0x38];
    s32 state;                  /* +0x48 */
    u8 pad4C[0x34];
    Vec00125100 pos;            /* +0x80 */
    u8 pad8C[0x1C8];
} Unit00125100;

typedef struct {
    u8 pad0[0x3C];
    s32 alpha;                  /* +0x3C */
    s32 colour[3];              /* +0x40 */
} Shadow00125100;

typedef struct {
    u8 pad0[0x3C];
    Vec00125100 light;          /* +0x3C */
} Stage00125100;

extern Unit00125100 D_00161B18_[] asm("btlUnits");
extern s32 btlFlareTexList;
extern f32 envShadowLightBlend;
extern Vec00125100 *envShadowLightPosition;
extern f32 envShadowMatrix[];
extern Stage00125100 btlLight;
extern Shadow00125100 envStageParam;
extern Part00125100 *UnitPartPosition(s32, s32);

#define NORMALIZE ((void (*)(Vec00125100 *))*(s32 *)njUnitVectorSlot)
#define BEGIN ((void (*)(void))*(s32 *)njPushMatrixExSlot)
#define DRAW ((void (*)(Vertex00125100 *, s32))*(s32 *)njDrawTexture3DExSetDataSlot)

#define SIDES(dir)                                              \
    if (dir.y <= -0.999f) {                                     \
        a = 1.0f;                                               \
        b = 0.0f;                                               \
        d = 1.0f;                                               \
        c = 0.0f;                                               \
        e = 0.0f;                                               \
    } else {                                                    \
        e = -njSqrt(1.0f - dir.y * dir.y);                        \
        d = fabsf(dir.y);                                       \
        dir.y = 0.0f;                                           \
        NORMALIZE(&dir);                                        \
        c = d * dir.x;                                          \
        b = -dir.x;                                             \
        a = dir.z;                                              \
        d *= dir.z;                                             \
    }

#define VERTICES()                      \
    verts[0].colour = envStageParam.colour[0] + envStageParam.colour[1] + envStageParam.colour[2]; \
    verts[1].v = 1.0f;                  \
    verts[2].v = 0.0f;                  \
    verts[1].u = 0.0f;                  \
    verts[0].v = 0.0f;                  \
    verts[0].u = 0.0f;                  \
    verts[3].v = 1.0f;                  \
    verts[3].u = 1.0f;                  \
    verts[2].u = 1.0f;

#define PARTS()                                                         \
    while (part != NULL) {                                              \
        part++;                                                         \
        r = part->radius;                                               \
        verts[0].colour &= 0xFFFFFF;                                    \
        if (r <= 0.0f || 300.0f < part->y || part->y < 0.0f) {          \
            if (r < 0.0f) {                                             \
                part = NULL;                                            \
            }                                                           \
        } else {                                                        \
            height = 300.0f - part->y;                                  \
            verts[0].colour += __fixunssfsi((f32) (u32) envStageParam.alpha * unit->shade * height * 0.0033333334f) & 0xFF000000; \
            verts[3].colour = verts[0].colour;                          \
            verts[2].colour = verts[0].colour;                          \
            verts[1].colour = verts[0].colour;                          \
            r *= 2.0f - height * 0.0033333334f;                         \
            verts[0].x = part->x - r * c;                               \
            verts[3].x = part->x + r * c;                               \
            verts[1].x = part->x - r * a;                               \
            verts[2].x = part->x + r * a;                               \
            verts[0].z = part->z - r * d;                               \
            verts[3].z = part->z + r * d;                               \
            verts[1].z = part->z - r * b;                               \
            verts[2].z = part->z + r * b;                               \
            verts[1].y = part->y;                                       \
            verts[2].y = part->y;                                       \
            verts[0].y = part->y + r * e;                               \
            verts[3].y = part->y - r * e;                               \
            DRAW(verts, 4);                                             \
        }                                                               \
    }

extern u32 __fixunssfsi(f32);
extern f32 fabsf(f32);

void EnvShadowDraw(void) {
    Unit00125100 *unit;
    Part00125100 *part;
    s32 i;
    f32 r;
    f32 height;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;

    ((void (*)(s32 *))*(s32 *)njSetTextureSlot)(&btlFlareTexList);
    ((void (*)(s32))*(s32 *)njSetTextureNumSlot)(0);
    ((void (*)(s32))*(s32 *)njDrawTexture3DExStartSlot)(1);
    if (envShadowLightBlend == 0.0f) {
        Vec00125100 dir;
        Vertex00125100 verts[4];

        BEGIN();
        njMultiMatrix(0, envShadowMatrix);
        dir = btlLight.light;
        NORMALIZE(&dir);
        SIDES(dir)
                VERTICES()
        for (i = 0, unit = D_00161B18_; i < 12; i++, unit++) {
            if (unit->state >= 2 && (unit->flags & 4) && 0.0f < unit->shade && (unit->flags & 1)) {
                part = UnitPartPosition(i, 0);
                PARTS()
            }
        }
        njPopMatrixEx();
    } else {
        Vertex00125100 verts[4];
        Vec00125100 v;

        VERTICES()
        for (i = 0, unit = D_00161B18_; i < 12; i++, unit++) {
            if (unit->state >= 2 && (unit->flags & 4) && 0.0f < unit->shade && (unit->flags & 1)) {
                part = UnitPartPosition(i, 0);
                v.x = unit->pos.x - envShadowLightPosition->x;
                v.y = unit->pos.y - envShadowLightPosition->y;
                v.z = unit->pos.z - envShadowLightPosition->z;
                NORMALIZE(&v);
                v.x = (v.x - btlLight.light.x) * envShadowLightBlend + btlLight.light.x;
                v.z = (v.z - btlLight.light.z) * envShadowLightBlend + btlLight.light.z;
                v.y = (v.y - btlLight.light.y) * envShadowLightBlend + btlLight.light.y;
                envShadowMatrix[6] = -v.z / v.y;
                envShadowMatrix[4] = -v.x / v.y;
                NORMALIZE(&v);
                SIDES(v)
                BEGIN();
                njMultiMatrix(0, envShadowMatrix);
                PARTS()
                njPopMatrixEx();
            }
        }
        envShadowMatrix[6] = -btlLight.light.z / btlLight.light.y;
        envShadowMatrix[4] = -btlLight.light.x / btlLight.light.y;
    }
    ((void (*)(void))*(s32 *)njDrawTexture3DExEndSlot)();
}

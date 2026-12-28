/* Parked: score 252. The order of the last few stores and two registers. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x, y, z;            /* +0x0 */
    f32 u, v;
    s32 colour;             /* +0xC */
} Unused00121260;

typedef struct {
    f32 x, y, z;
    s32 colour;             /* +0xC */
} Point00121260;

typedef struct {
    f32 x, y, z, w;
} Vec00121260;

typedef struct {
    f32 life;
    f32 x, y, z;            /* +0x4 */
    u8 pad10[0xC];
    s32 spin[3];            /* +0x1C */
    u8 pad28[0xC];
} Shard00121260;

typedef struct {
    s32 state;
    Shard00121260 shards[12];
} Burst00121260;

typedef struct {
    Burst00121260 *burst;
    u8 pad4[0x1C];
} Slot00121260;

extern Slot00121260 btlSparks[];
extern u32 __fixunssfsi(f32);

#define FLUSH ((void (*)(Point00121260 *, s32)) *(s32 *)njDrawPolygon3DExSetDataSlot)
#define TURN ((s32 (*)(s32, Vec00121260 *, Point00121260 *)) *(s32 *)njCalcPointSlot)

/* Draws the shards of one burst. */
void func_00121260(s32 slot) {
    Shard00121260 *shard = btlSparks[slot].burst->shards;
    Point00121260 point[3];
    Vec00121260 from;
    f32 glow;
    f32 total;
    f32 y0, y1, y2;
    u32 colour;
    s32 i;

    ((void (*)(s32)) *(s32 *)njDrawPolygon3DExStartSlot)(1);
    for (i = 11; i >= 0; i--, shard++) {
        if (shard->life > 0.0f) {
            ((void (*)(void)) *(s32 *)njPushMatrixExSlot)();
            ((void (*)(s32)) *(s32 *)njUnitMatrixSlot)(0);
            ((void (*)(s32, s32, s32, s32)) *(s32 *)njRotateXYZSlot)(0, shard->spin[0], shard->spin[1], shard->spin[2]);
            from.y = 0.0f;
            from.x = 0.0f;
            from.z = 15.0f;
            TURN(0, &from, &point[0]);
            from.x = 12.975f;
            from.z = -7.5f;
            TURN(0, &from, &point[1]);
            from.x = -12.975f;
            TURN(0, &from, &point[2]);
            ((s32 (*)(void)) *(s32 *)njPopMatrixExSlot)();
            y0 = point[0].y;
            y1 = point[1].y;
            y2 = point[2].y;
            glow = fabsf(y0) + fabsf(y1) + fabsf(y2);
            glow = 1.0f - glow / 30.0f;
            if (glow < 0.0f) {
                glow = 0.0f;
            }
            colour = (((s32)(glow * 8388608.0f) & 0xFF0000) + 0x7F0000) |
                     (((s32)(glow * 40960.0f) & 0xFF00) + 0x5F00) | ((s32)(glow * 255.0f) & 0xFF);
            colour |= __fixunssfsi(shard->life * 4278190080.0f) & 0xFF000000;
            point[0].x += shard->x;
            point[1].colour = point[2].colour = point[0].colour = colour;
            point[0].y = y0 + shard->y;
            point[0].z += shard->z;
            point[1].x += shard->x;
            point[1].y = y1 + shard->y;
            point[1].z += shard->z;
            point[2].x += shard->x;
            point[2].y = y2 + shard->y;
            point[2].z += shard->z;
            FLUSH(point, 3);
            point[0].y = point[2].y = point[1].y = 0.01f;
            point[1].colour = point[2].colour = point[0].colour = point[0].colour & 0xFF000000;
            FLUSH(point, 3);
        }
    }
    ((void (*)(void)) *(s32 *)njDrawPolygon3DExEndSlot)();
}

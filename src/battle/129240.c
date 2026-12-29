#include "common.h"
#include "ninja.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Vertex00129240;
typedef struct {
    u32 colour;
    f32 x;
    f32 z;
    f32 radius;
} Ring00129240;
typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0x24];
    f32 radius;
    u8 pad74[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x1C8];
} Unit00129240;
extern Unit00129240 btlUnits[];
extern Ring00129240 btlAttackAreaMarks[];
extern void BtlSortListAlloc12();
extern void BtlSortListFree12();

#define SIN(a) ((f32 (*)(s32))*(s32 *)njSinSlot)(a)
#define COS(a) ((f32 (*)(s32))*(s32 *)njCosSlot)(a)

/* Draws the arena's wall, the units' circles and the target rings. */
void BtlPathDebugDraw(void) {
    NJS_POINT3COL wall;
    NJS_POINT3COL circle;
    Vertex00129240 ring[34];
    Unit00129240 *unit;
    Ring00129240 *mark;
    f32 x;
    f32 z;
    s32 angle;
    s32 n;
    s32 i;
    s32 j;
    s32 step;
    s32 turn;
    s32 k;
    s32 m;

    BtlSortListAlloc12(&wall, 4);
    for (i = 0; i < 4; i++) {
        wall.col[i].color = 0x40F00000;
    }
    wall.p[0].y = wall.p[2].y = 0.0f;
    wall.p[1].y = wall.p[3].y = 100.0f;
    for (i = 0; i < 32; i++) {
        wall.p[0].x = wall.p[1].x = SIN(i << 11) * 900.0f;
        wall.p[0].z = wall.p[1].z = COS(i << 11) * 900.0f;
        wall.p[2].x = wall.p[3].x = SIN((i + 1) << 11) * 900.0f;
        wall.p[2].z = wall.p[3].z = COS((i + 1) << 11) * 900.0f;
        ((void (*)(NJS_POINT3COL *, s32, s32))*(s32 *)njDrawTriangle3DSlot)(&wall, 2, 0x62);
    }
    unit = btlUnits;
    n = 16;
    BtlSortListFree12(&wall);
    BtlSortListAlloc12(&circle, 0x22);
    for (k = 0; k < (n + 1) * 2; k++) {
        circle.col[k].color = 0x4000C000;
    }
    for (k = 0; k < 12; k++, unit++) {
        if (unit->state >= 2) {
            for (j = 0; j <= n; j++) {
                angle = (s32)((f32)(j << 16) / (f32)n);
                x = unit->x + unit->radius * SIN(angle);
                circle.p[j * 2].x = circle.p[j * 2 + 1].x = x;
                z = unit->z + unit->radius * COS(angle);
                circle.p[j * 2].z = circle.p[j * 2 + 1].z = z;
                circle.p[j * 2].y = 0.0f;
                circle.p[j * 2 + 1].y = 100.0f;
            }
            ((void (*)(NJS_POINT3COL *, s32, s32))*(s32 *)njDrawTriangle3DSlot)(&circle, n * 2, 0x62);
        }
    }
    mark = btlAttackAreaMarks;
    BtlSortListFree12(&circle);
    for (k = 0; k < 17; k++) {
        ring[k * 2].y = 0.0f;
        ring[k * 2 + 1].y = 200.0f;
    }
    ((s32 (*)(s32))*(s32 *)njDrawPolygon3DExStartSlot)(1);
    for (m = 0; m < 12; m++, mark++) {
        if (mark->colour > 0xFFFFFF) {
            mark->colour -= 0x2000000;
            if (mark->colour == 0xF7FFFFFF) {
                mark->colour = 0x80FFFFFF;
            }
            for (step = 0; step < 17; step++) {
                ring[step * 2].colour = ring[step * 2 + 1].colour = mark->colour;
                turn = (s32)((f32)(step << 16) * 0.0625f);
                ring[step * 2].x = ring[step * 2 + 1].x = mark->x + mark->radius * SIN(turn);
                ring[step * 2].z = ring[step * 2 + 1].z = mark->z + mark->radius * COS(turn);
            }
            ((void (*)(Vertex00129240 *, s32))*(s32 *)njDrawPolygon3DExSetDataSlot)(ring, 0x22);
        }
    }
    ((void (*)(void))*(s32 *)njDrawPolygon3DExEndSlot)();
}

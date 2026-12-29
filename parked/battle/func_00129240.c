/* Parked: score 2720. The wall, circles and target rings; the two colour fills and register choice differ. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec00129240;
typedef struct  {
    Vec00129240 *points;
    u32 *colours;
    s32 unk8;
    s32 unkC;
} Strip00129240;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Vertex00129240;
typedef struct  {
    u32 colour;
    f32 x;
    f32 z;
    f32 radius;
} Ring00129240;
typedef struct  {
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

#define COS(a) ((f32 (*)(s32))*(s32 *)njSinSlot)(a)
#define SIN(a) ((f32 (*)(s32))*(s32 *)njCosSlot)(a)

static inline void Fill(Strip00129240 *strip, u32 colour, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        strip->colours[i] = colour;
    }
}

/* Draws the arena's wall, the units' circles and the target rings. */
void BtlPathDebugDraw(void) {
    Strip00129240 wall;
    Strip00129240 circle;
    Vertex00129240 ring[34];
    Unit00129240 *unit;
    Ring00129240 *mark;
    f32 x;
    f32 z;
    s32 angle;
    s32 n;
    s32 i;
    s32 j;
    s32 j_b;
    s32 k;

    BtlSortListAlloc12(&wall, 4);
    for (i = 0; i < 4; i++) {
        ((volatile Strip00129240 *)&wall)->colours[i] = 0x40F00000;
    }
    wall.points[0].y = 0.0f;
    wall.points[1].y = 100.0f;
    wall.points[2].y = 0.0f;
    wall.points[3].y = 100.0f;
    for (i = 0; i < 32; i++) {
        wall.points[0].x = wall.points[1].x = COS(i << 11) * 900.0f;
        wall.points[0].z = wall.points[1].z = SIN(i << 11) * 900.0f;
        wall.points[2].x = wall.points[3].x = COS((i + 1) << 11) * 900.0f;
        wall.points[2].z = wall.points[3].z = SIN((i + 1) << 11) * 900.0f;
        ((void (*)(Strip00129240 *, s32, s32))*(s32 *)njDrawTriangle3DSlot)(&wall, 2, 0x62);
    }
    BtlSortListFree12(&wall);
    n = 16;
    BtlSortListAlloc12(&circle, 0x22);
    for (i = 0; i < (n + 1) * 2; i++) {
        circle.colours[i] = 0x4000C000;
    }
    for (k = 0, unit = btlUnits; k < 12; k++, unit++) {
        if (unit->state >= 2) {
            for (j_b = 0; j_b <= n; j_b++) {
                angle = (s32)((f32)(j_b << 16) / (f32)n);
                x = unit->x + unit->radius * COS(angle);
                circle.points[j_b * 2].x = circle.points[j_b * 2 + 1].x = x;
                z = unit->z + unit->radius * SIN(angle);
                circle.points[j_b * 2].z = circle.points[j_b * 2 + 1].z = z;
                circle.points[j_b * 2].y = 0.0f;
                circle.points[j_b * 2 + 1].y = 100.0f;
            }
            ((void (*)(Strip00129240 *, s32, s32))*(s32 *)njDrawTriangle3DSlot)(&circle, n * 2, 0x62);
        }
    }
    BtlSortListFree12(&circle);
    for (i = 0; i < 17; i++) {
        ring[i * 2].y = 0.0f;
        ring[i * 2 + 1].y = 200.0f;
    }
    ((s32 (*)(s32))*(s32 *)njDrawPolygon3DExStartSlot)(1);
    for (k = 0, mark = btlAttackAreaMarks; k < 12; k++, mark++) {
        if (mark->colour > 0xFFFFFF) {
            mark->colour -= 0x2000000;
            if (mark->colour == 0xF7FFFFFF) {
                mark->colour = 0x80FFFFFF;
            }
            for (j = 0; j < 17; j++) {
                ring[j * 2].colour = ring[j * 2 + 1].colour = mark->colour;
                angle = (s32)((f32)(j << 16) * 0.0625f);
                ring[j * 2].x = ring[j * 2 + 1].x = mark->x + mark->radius * COS(angle);
                ring[j * 2].z = ring[j * 2 + 1].z = mark->z + mark->radius * SIN(angle);
            }
            ((void (*)(Vertex00129240 *, s32))*(s32 *)njDrawPolygon3DExSetDataSlot)(ring, 0x22);
        }
    }
    ((void (*)(void))*(s32 *)njDrawPolygon3DExEndSlot)();
}

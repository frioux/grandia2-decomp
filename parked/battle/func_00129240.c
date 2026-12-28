#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec00129240;

typedef struct {
    Vec00129240 *points;
    u32 *colours;
    s32 unk8;
    s32 unkC;
} Strip00129240;

typedef struct {
    f32 x, y, z;
    u32 colour;
} Vertex00129240;

typedef struct {
    u32 colour;
    f32 x, z, radius;
} Ring00129240;

typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0x24];
    f32 radius;             /* +0x70 */
    u8 pad74[0xC];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C8];
} Unit00129240;

extern Unit00129240 D_00161B18[];
extern Ring00129240 D_0016D828[];

extern void func_0010AE68(Strip00129240 *strip, s32 count);
extern void func_0010AED8(Strip00129240 *strip);

#define COS(a) (*(f32 (**)(s32))0x100A44)(a)
#define SIN(a) (*(f32 (**)(s32))0x100598)(a)

/* Draws the arena's wall, the units' circles and the target rings. */
void func_00129240(void) {
    Strip00129240 wall;
    Strip00129240 circle;
    Vertex00129240 ring[17][2];
    Unit00129240 *unit;
    Ring00129240 *mark;
    f32 x;
    f32 z;
    f32 c;
    s32 angle;
    s32 n;
    s32 i;
    s32 j;

    func_0010AE68(&wall, 4);
    for (i = 0; i < 4; i++) {
        wall.colours[i] = 0x40F00000;
    }
    wall.points[0].y = 0.0f;
    wall.points[1].y = 100.0f;
    wall.points[2].y = 0.0f;
    wall.points[3].y = 100.0f;
    for (i = 0; i < 32; i++) {
        wall.points[1].x = wall.points[0].x = COS(i << 11) * 900.0f;
        wall.points[1].z = wall.points[0].z = SIN(i << 11) * 900.0f;
        wall.points[3].x = wall.points[2].x = COS((i + 1) << 11) * 900.0f;
        wall.points[3].z = wall.points[2].z = SIN((i + 1) << 11) * 900.0f;
        (*(void (**)(Strip00129240 *, s32, s32))0x10064C)(&wall, 2, 0x62);
    }
    func_0010AED8(&wall);
    n = 16;
    func_0010AE68(&circle, 0x22);
    for (i = 0; i < 0x22; i++) {
        circle.colours[i] = 0x4000C000;
    }
    for (i = 0; i < 12; i++) {
        unit = &D_00161B18[i];
        if (unit->state >= 2) {
            for (j = 0; j <= n; j++) {
                angle = (s32)((f32)(j << 16) / (f32)n);
                c = COS(angle);
                x = unit->x + unit->radius * c;
                circle.points[j * 2].x = circle.points[j * 2 + 1].x = x;
                c = SIN(angle);
                z = unit->z + unit->radius * c;
                circle.points[j * 2].z = circle.points[j * 2 + 1].z = z;
                circle.points[j * 2].y = 0.0f;
                circle.points[j * 2 + 1].y = 100.0f;
            }
            (*(void (**)(Strip00129240 *, s32, s32))0x10064C)(&circle, n * 2, 0x62);
        }
    }
    func_0010AED8(&circle);
    for (i = 16; i >= 0; i--) {
        ring[i][0].y = 0.0f;
        ring[i][1].y = 200.0f;
    }
    (*(void (**)(s32))0x1005FC)(1);
    for (i = 0; i < 12; i++) {
        mark = &D_0016D828[i];
        if (mark->colour > 0xFFFFFF) {
            mark->colour -= 0x2000000;
            if (mark->colour == 0xF7FFFFFF) {
                mark->colour = 0x80FFFFFF;
            }
            for (j = 0; j < 17; j++) {
                ring[j][0].colour = ring[j][1].colour = mark->colour;
                angle = (s32)((f32)(j << 16) * 0.0625f);
                c = COS(angle);
                ring[j][0].x = ring[j][1].x = mark->x + mark->radius * c;
                c = SIN(angle);
                ring[j][0].z = ring[j][1].z = mark->z + mark->radius * c;
            }
            (*(void (**)(Vertex00129240 *, s32))0x1005F8)(&ring[0][0], 0x22);
        }
    }
    (*(void (**)(void))0x1005F4)();
}

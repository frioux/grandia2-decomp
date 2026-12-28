/* PARKED at score 805: register allocation and instruction order differ. */
#include "common.h"

typedef struct {
    f32 *points;
    u32 *colors;
    s32 unk8;
    s32 count;
} Lines;

typedef struct {
    u8 pad0[0x24];
    u8 *model;
} Character;

typedef struct {
    f32 center[3];
    f32 radius;
} Circle;

extern u8 *D_0023A3D4; /* drawing work memory */
extern Character *func_001CEE38(s32);
extern void func_002147A0(s32, f32 *, f32 *);

/* parked: the two output addresses of the sine call are not kept in saved
 * registers */
/* a grey circle around a point, at the leader's height above it */
void func_0018BA20(Circle *circle) {
    Lines lines;
    f32 sine;
    f32 cosine;
    f32 *point;
    u32 *color;
    f32 radius;
    f32 height;
    long step = 0x2000;
    void (**draw)(Lines *, s32, s32) = (void (**)(Lines *, s32, s32))0x1005D8;
    s32 angle = 0;
    s16 i;

    color = (u32 *)D_0023A3D4;
    point = (f32 *)(D_0023A3D4 + 0x40);
    radius = circle->radius;
    lines.colors = color;
    lines.points = point;
    lines.unk8 = 0;
    height = *(f32 *)(func_001CEE38(0)->model + 0xC);
    for (i = 8; i >= 0; i--) {
        func_002147A0(angle, &sine, &cosine);
        angle += step;
        point[0] = circle->center[0] + cosine * radius;
        point[1] = circle->center[1] + height;
        ((union { __typeof__(point[2]) v; char b; } *) &(point[2]))->v = circle->center[2] + sine * radius;
        *color = 0xFFC0C0C0;
        point += 3;
        color++;
    }
    ((union { __typeof__(lines.count) v; char b; } *) &(lines.count))->v = (angle = 9);
    (*draw)(&lines, 8, 2);
}

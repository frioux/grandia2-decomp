/*
 * The borders of a map: where characters may not walk. The border debug page
 * draws them.
 */
#ifndef FIELD_BORDER_H
#define FIELD_BORDER_H

#include "common.h"
#include "ninja.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    NJS_VECTOR point[1];
} BorderLine;

typedef struct {
    NJS_VECTOR pos;
    f32 radius;
} BorderCircle;

void DebugDrawBorderLine(BorderLine *line);
void DebugDrawBorderFence(BorderLine *line, s32 color, f32 height);
void DebugDrawBorderCircle(BorderCircle *circle);
void DebugDrawBorderCylinder(BorderCircle *circle, s32 color, f32 height);

/* the first argument is what to draw, then the number of lines or triangles
 * and the drawing attributes */
#define njDrawLine3D ((void (*)(NJS_POINT3COL *, s32, s32))*(s32 *)0x1005D8)
#define njDrawTriangleStrip3D ((void (*)(NJS_POINT3COL *, s32, s32))*(s32 *)0x10064C)

/* drawing work memory */
extern u8 *D_0023A3D4;

/* the leader, as far as the drawing needs it */
typedef struct {
    u8 pad0[8];
    NJS_VECTOR pos;
} BorderModel;

typedef struct {
    u8 pad0[0x24];
    BorderModel *model;
} BorderActor;

BorderActor *func_001CEE38(s32 index);
void func_002147A0(s32 angle, f32 *s, f32 *c);

#endif

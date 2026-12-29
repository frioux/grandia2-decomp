/* PARKED at score 455: the loop keeps the vertex and colour addresses in
 * other registers. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 top;
    Vec3 bottom;
} Edge;

typedef struct {
    s32 top;
    s32 bottom;
} EdgeColor;

typedef struct {
    u8 pad0[8];
    Vec3 pos;
    f32 radius;
} Cylinder;

typedef struct {
    Edge *edges;
    EdgeColor *colors;
    s32 unk8;
    s32 count;
} Strip;

typedef struct {
    u8 pad0[8];
    Vec3 pos;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} Member;

extern u8 *gFieldWorkBuffer;

Member *PartyMemberGet(s32 index);
void MtxSinCos(s32 angle, f32 *s, f32 *c);

void DebugDrawWallCylinder(f32 *circle, s32 color, f32 height)
{
  Strip strip;
  f32 s;
  f32 c;
  Vec3 *v;
  s32 *col;
  Edge *edges;
  EdgeColor *colors;
  f32 top;
  f32 bottom;
  f32 new_var;
  f32 y;
  s32 angle;
  s32 i;
  edges = (Edge *) (gFieldWorkBuffer + 0x80);
  colors = (EdgeColor *) gFieldWorkBuffer;
  y = PartyMemberGet(0)->model->pos.y;
  top = y + height;
  bottom = y - height;
  new_var = circle[3];
  strip.colors = colors;
  strip.edges = edges;
  strip.unk8 = 0;
  angle = 0;
  for (i = 0; i < 9; i++)
  {
    MtxSinCos(angle, &s, &c);
    angle += 0x2000;
    edges[i].top.x = circle[0] + (c * new_var);
    edges[i].top.y = top;
    edges[i].top.z = circle[2] + (s * new_var);
    do
    {
    }
    while (0);
    colors[i].top = color;
    edges[i].bottom.x = circle[0] + (c * new_var);
    do
    {
    }
    while (0);
    edges[i].bottom.y = bottom;
    edges[i].bottom.z = circle[2] + (s * new_var);
    do
    {
    }
    while (0);
    colors[i].bottom = color;
  }

  strip.count = 0x12;
  ((void (*)(Strip *, s32, s32)) (*((s32 *) 0x10064C)))(&strip, 0x10, (!(((color >> 24) & 0xFF) == 0xFF)) ? (0x62) : (0x22));
}

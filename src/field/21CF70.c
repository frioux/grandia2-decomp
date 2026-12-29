#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S21CF70;

extern S21CF70 gDbgCrossVerts[6];
extern u8 gDbgCrossLines[];

void DbgDrawCross(S21CF70 *pos, f32 size) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    size *= 0.5f;
    gDbgCrossVerts[0].x = x - size;
    gDbgCrossVerts[0].y = y;
    gDbgCrossVerts[0].z = z;
    gDbgCrossVerts[1].x = x + size;
    gDbgCrossVerts[1].y = y;
    gDbgCrossVerts[1].z = z;
    gDbgCrossVerts[2].x = x;
    gDbgCrossVerts[2].y = y - size;
    gDbgCrossVerts[2].z = z;
    gDbgCrossVerts[3].x = x;
    gDbgCrossVerts[3].y = y + size;
    gDbgCrossVerts[3].z = z;
    gDbgCrossVerts[4].x = x;
    gDbgCrossVerts[4].y = y;
    gDbgCrossVerts[4].z = z - size;
    gDbgCrossVerts[5].x = x;
    gDbgCrossVerts[5].y = y;
    gDbgCrossVerts[5].z = z + size;
    njDrawLine3D(gDbgCrossLines, 3, 0);
}

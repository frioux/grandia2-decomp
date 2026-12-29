#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S21CF70;

extern S21CF70 gDbgAxesVerts[6];
extern u8 gDbgAxesLines[];

void DbgDrawAxes(f32 size) {
    gDbgAxesVerts[0].x = size * -1.0;
    gDbgAxesVerts[1].x = size;
    gDbgAxesVerts[2].y = size * -1.0;
    gDbgAxesVerts[3].y = size;
    gDbgAxesVerts[4].z = size * -1.0;
    gDbgAxesVerts[5].z = size;
    njDrawLine3D(gDbgAxesLines, 3, 0);
}

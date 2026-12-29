#include "common.h"

extern void njDrawPrimitive2D(s32, s32, s32, s32);

void njDrawTriangle2D(s32 a, s32 b, s32 c) {
    njDrawPrimitive2D(8, a, b, c);
}

typedef struct {
    u8 pad[0xC];
    void *unkC;
} O;
extern void thPolygon3DPoint3ColEntry(O *, void *);
void njDrawTriangle3D(O *o) {
    thPolygon3DPoint3ColEntry(o, o->unkC);
}

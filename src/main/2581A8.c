#include "common.h"

extern char D_003FC330[];
extern void scePrintf(char *);
extern char D_003FC340[];
extern char D_003FC358[];

void njDistanceP2PL(void) {
    scePrintf(D_003FC330);
}

void njDistancePL2PL(void) {
    scePrintf(D_003FC340);
}

void njDrawCircle2D(void) {
    scePrintf(D_003FC358);
}

typedef struct  {
    s32 a;
    f32 b;
    u32 c;
} S;
extern s32 njCurrentTextureNum;
extern s32 thTexListGetNum(s32);
extern void __th_PolygonEntry(s32, void *, S *, void *, u64);

void njDrawPrimitive2D(void *a, s32 b, void *c, s32 d, f32 f) {
    S s;
    s32 t = 0;
    if (d < 0) {
        t = thTexListGetNum(njCurrentTextureNum);
    }
    s.a = b;
    {
        u8 blend = (d & 0x40) >> 5;

        s.b = f;
        s.c = d;
        __th_PolygonEntry(t, a, &s, c, blend);
    }
}

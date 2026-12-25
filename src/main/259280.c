#include "common.h"

extern char D_003FC538[];
extern void func_002A6A80(char *);
extern char D_003FC550[];
extern char D_003FC568[];
extern char D_003FC580[];
extern char D_003FC598[];
extern char D_003FC5B0[];

void njGetMotionRotate(void) {
    func_002A6A80(D_003FC538);
}

void njGetMotionScale(void) {
    func_002A6A80(D_003FC550);
}

void njGetMotionTranslate(void) {
    func_002A6A80(D_003FC568);
}

void njGetPaletteData(void) {
    func_002A6A80(D_003FC580);
}

void njGetPaletteMode(void) {
    func_002A6A80(D_003FC598);
}

void njGetPeripheral(void) {
    func_002A6A80(D_003FC5B0);
}

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;

void func_002592E0(Vec *tri, Vec *normal) {
    Vec a;
    Vec b;
    f32 normalX;
    a.x = tri[1].x - tri[0].x;
    a.y = tri[1].y - tri[0].y;
    a.z = tri[1].z;
    a.z = a.z - tri[0].z; /* two statements are needed to match */
    b.x = tri[2].x - tri[0].x;
    b.y = tri[2].y - tri[0].y;
    b.z = tri[2].z - tri[0].z;
    normalX = (a.y * b.z) - (a.z * b.y);
    normal->y = (a.z * b.x) - (a.x * b.z);
    normal->z = (a.x * b.y) - (a.y * b.x);
    normal->x = normalX;
}

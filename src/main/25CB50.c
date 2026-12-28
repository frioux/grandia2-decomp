#include "common.h"

extern char D_003FCE78[];
extern void scePrintf(char *);
extern s32 D_002E6C20;
extern s32 D_002E6C24;

void njSetColorClamp(void) {
    scePrintf(D_003FCE78);
}

void njSetConstantAttr(s32 arg0, s32 arg1) {
    D_002E6C20 = arg0;
    D_002E6C24 = arg1;
}

typedef struct {
    f32 x, y, z, w;
} V;
extern V D_002E6C28;
extern u32 D_002E7154;

void njSetConstantMaterial(V *v) {
    D_002E7154 = ((u8)(v->x * 100.0f) << 24) | ((u8)(v->y * 100.0f) << 16) | ((u8)(v->z * 100.0f) << 8) | (u8)(v->w * 100.0f);
    D_002E6C28.x = v->x;
    D_002E6C28.y = v->y;
    D_002E6C28.z = v->z;
    D_002E6C28.w = v->w;
}

#include "common.h"

extern char D_003FCE78[];
extern void scePrintf(char *);
extern s32 njConstantAttrAnd;
extern s32 njConstantAttrOr;

void njSetColorClamp(void) {
    scePrintf(D_003FCE78);
}

void njSetConstantAttr(s32 arg0, s32 arg1) {
    njConstantAttrAnd = arg0;
    njConstantAttrOr = arg1;
}

typedef struct {
    f32 x, y, z, w;
} V;
extern V njConstantMaterial;
extern u32 D_002E7154;

void njSetConstantMaterial(V *v) {
    D_002E7154 = ((u8)(v->x * 100.0f) << 24) | ((u8)(v->y * 100.0f) << 16) | ((u8)(v->z * 100.0f) << 8) | (u8)(v->w * 100.0f);
    njConstantMaterial.x = v->x;
    njConstantMaterial.y = v->y;
    njConstantMaterial.z = v->z;
    njConstantMaterial.w = v->w;
}

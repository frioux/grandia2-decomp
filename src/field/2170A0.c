#include "common.h"
#include "slots.h"
#pragma cc 991111-01

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 alpha;
} S2170A0;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} ConstantMaterial;

void ChrModelAlphaSet(S2170A0 *obj) {
    ConstantMaterial color;
    f32 alpha;
    s32 mode;

    if (obj->alpha == 0xFF) {
        njControl3D(**(s32 **) 0x102034 & ~0x830);
    } else {
        alpha = obj->alpha / 255.0f;
        if (obj->flags & 1) {
            mode = 0x810;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
            color.a = alpha;
        } else {
            mode = 0x820;
            color.a = alpha - 1.0f;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
        }
        njControl3D(**(s32 **) 0x102034 | mode);
        njSetConstantAttr(0xFFFFFFFF, 0x800);
        njSetConstantMaterial(&color);
    }
}

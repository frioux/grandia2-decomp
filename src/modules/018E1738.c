#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod18EDrawExtra(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    M(f32, v4, 0x8) = M(f32, v4, 0x34);
    M(f32, v4, 0xc) = M(f32, v4, 0x38);
    M(f32, v4, 0x10) = M(f32, v4, 0x3c);
    if (M(f32, v4, 0x4c) < 1.0f) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10 = (M(f32, v4, 0x4c) - 1.0f);
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
    }
    njSetTexture(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x24));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 107);
    njCnkEasyDrawObject(v4);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 107);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
}

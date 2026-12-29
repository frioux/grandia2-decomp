#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod18BDrawExtra(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    njSetTexture(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x24));
    if (M(f32, v4, 0x280) < 1.0f) {
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10 = (M(f32, v4, 0x280) - 1.0f);
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
    }
    M(f32, v4, 0x8) = M(f32, v4, 0x1a0);
    M(f32, v4, 0xc) = M(f32, v4, 0x1a4);
    M(f32, v4, 0x10) = M(f32, v4, 0x1a8);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 5);
    njCnkEasyDrawObject(v4);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 5);
    M(f32, v4, 0x3c) = M(f32, v4, 0x1ac);
    M(f32, v4, 0x40) = M(f32, v4, 0x1b0);
    M(f32, v4, 0x44) = M(f32, v4, 0x1b4);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 9);
    njCnkEasyDrawObject((v4 + 52));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 9);
    M(f32, v4, 0x70) = M(f32, v4, 0x1b8);
    M(f32, v4, 0x74) = M(f32, v4, 0x1bc);
    M(f32, v4, 0x78) = M(f32, v4, 0x1c0);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 10);
    njCnkEasyDrawObject((v4 + 104));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 10);
    M(f32, v4, 0xa4) = M(f32, v4, 0x1c4);
    M(f32, v4, 0xa8) = M(f32, v4, 0x1c8);
    M(f32, v4, 0xac) = M(f32, v4, 0x1cc);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 15);
    njCnkEasyDrawObject((v4 + 156));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 15);
    M(f32, v4, 0xd8) = M(f32, v4, 0x1d0);
    M(f32, v4, 0xdc) = M(f32, v4, 0x1d4);
    M(f32, v4, 0xe0) = M(f32, v4, 0x1d8);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 16);
    njCnkEasyDrawObject((v4 + 208));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 16);
    M(f32, v4, 0x10c) = M(f32, v4, 0x1dc);
    M(f32, v4, 0x110) = M(f32, v4, 0x1e0);
    M(f32, v4, 0x114) = M(f32, v4, 0x1e4);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 19);
    njCnkEasyDrawObject((v4 + 0x104));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 19);
    M(f32, v4, 0x140) = M(f32, v4, 0x1e8);
    M(f32, v4, 0x144) = M(f32, v4, 0x1ec);
    M(f32, v4, 0x148) = M(f32, v4, 0x1f0);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 20);
    njCnkEasyDrawObject((v4 + 0x138));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 20);
    M(f32, v4, 0x174) = M(f32, v4, 0x1f4);
    M(f32, v4, 0x178) = M(f32, v4, 0x1f8);
    M(f32, v4, 0x17c) = M(f32, v4, 0x1fc);
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 22);
    njCnkEasyDrawObject((v4 + 0x16c));
    ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 22);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
}

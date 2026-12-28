#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlLightPtr[];

void func_01083CA8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    s32 v40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    f32 v50;
    f32 v54;
    f32 v58;
    f32 v5C;
    f32 v60;
    f32 v64;
    f32 v68;
    f32 v6C;
    v4 = M(s32, a0, 0x118);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
    func_0025DD90(1);
    *(Block12 *)((u8 *)&v10) = M(Block12, *(s32 *)btlLightPtr, 60);
    njUnitVector(((u8 *)&v10));
    func_0025E0A0(v10, v14, v18);
    func_0025DDC0(1, 1.1f, 1.1f, 1.1f);
    func_0025DFA0(1, 1);
    func_0025DFF8(1, 1.1f);
    func_0025DDA0(1, 1.0f);
    func_0025DD20(0);
    func_0025E0B8(0);
    func_0025DE00();
    njSetTexture(M(s32, v4, 0x8));
    if (M(s32, v4, 0x1c) > 0) {
        v20 = (v4 + 28);
        v30 = 0.2f;
        v34 = v38 = v3C = 0.0f;
        njSetConstantMaterial(((u8 *)&v30));
        M(f32, M(s32, v4, 0xc), 0x8) = M(f32, v20, 0x10);
        M(f32, M(s32, v4, 0xc), 0xc) = M(f32, v20, 0x14);
        M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v20, 0x18);
        M(s32, M(s32, v4, 0xc), 0x18) = M(s32, v20, 0x1c);
        M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x28) = (M(f32, v20, 0x8) * M(f32, v20, 0x4));
        M(f32, M(s32, v4, 0xc), 0x24) = (M(f32, v20, 0xc) * M(f32, v20, 0x4));
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
    }
    v20 = (v4 + 60);
    v40 = 0;
    for (; v40 < 32; v40 = (v40 + 1), v20 = (v20 + 64)) {
        if (*(f32 *)v20 <= 0.0f) continue;
        v50 = ((*(f32 *)v20 * 1.5f) - 1.0f);
        v54 = v58 = v5C = 0.0f;
        njSetConstantMaterial(((u8 *)&v50));
        M(f32, M(s32, v4, 0x10), 0x8) = M(f32, v20, 0x4);
        M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v20, 0x8);
        M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v20, 0xc);
        M(s32, M(s32, v4, 0x10), 0x14) = M(s32, v20, 0x1c);
        M(s32, M(s32, v4, 0x10), 0x18) = M(s32, v20, 0x20);
        M(s32, M(s32, v4, 0x10), 0x1c) = M(s32, v20, 0x24);
        M(f32, M(s32, v4, 0x10), 0x20) = M(f32, v20, 0x34);
        M(f32, M(s32, v4, 0x10), 0x24) = M(f32, v20, 0x38);
        M(f32, M(s32, v4, 0x10), 0x28) = M(f32, v20, 0x3c);
        njCnkGaMultiDrawObject(M(s32, v4, 0x10));
    }
    v60 = v64 = v68 = v6C = 1.0f;
    njSetConstantMaterial(((u8 *)&v60));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

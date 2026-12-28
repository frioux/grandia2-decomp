#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01247B08(f32);

void func_01243728(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    u8 v10[0x60];
    s32 v70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    f32 v80;
    f32 v84;
    f32 v88;
    s32 pad8C;
    s32 v90;
    s32 v94;
    s32 v98;
    s32 v9C;
    s32 vA0;
    s32 vA4;
    f32 vA8;
    f32 vAC;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture((a1 + 60));
    njSetTextureNum(0);
    njDrawTexture3DExStart(1);
    v70 = ((u8 *)v10);
    M(s32, v70, 0xc) = 0;
    M(f32, v70, 0x10) = 1.0f;
    v70 = (v70 + 24);
    M(f32, v70, 0xc) = 1.0f;
    M(f32, v70, 0x10) = 1.0f;
    v70 = (v70 + 24);
    M(s32, v70, 0xc) = 0;
    M(s32, v70, 0x10) = 0;
    v70 = (v70 + 24);
    M(f32, v70, 0xc) = 1.0f;
    M(s32, v70, 0x10) = 0;
    v98 = (a1 + 0x1e4);
    v9C = (a1 + 0x4284);
    vA0 = 0;
    while (((u32)v98 < v9C)) {
        vA8 = 0;
        v90 = (v98 + 0x24c);
        v94 = (v98 + 0x164c);
        while (((u32)v90 < v94)) {
            vA8 = (vA8 + M(f32, v90, 0xc));
            v80 = ((M(f32, v98, 0x14) + M(f32, v98, 0x240)) + (M(f32, v98, 0x20) * vA8));
            v84 = ((M(f32, v98, 0x18) + M(f32, v98, 0x244)) + (M(f32, v98, 0x24) * vA8));
            v88 = ((M(f32, v98, 0x1c) + M(f32, v98, 0x248)) + (M(f32, v98, 0x28) * vA8));
            vAC = ((M(f32, v90, 0xc) * 1.4142135f) * 3.0f);
            vA4 = (((func_01247B08((M(f32, v90, 0x10) * 255.0f))) << 24) | 0xffffff);
            v70 = ((u8 *)v10);
            *(f32 *)v70 = (v80 + (njCos(((M(s32, v90, 0x8)) + 0x4000)) * vAC));
            M(f32, v70, 0x4) = v84;
            M(f32, v70, 0x8) = (v88 + (njSin(((M(s32, v90, 0x8)) + 0x4000)) * vAC));
            M(s32, v70, 0x14) = vA4;
            v70 = (v70 + 24);
            *(f32 *)v70 = (v80 + (njCos(M(s32, v90, 0x8)) * vAC));
            M(f32, v70, 0x4) = v84;
            M(f32, v70, 0x8) = (v88 + (njSin(M(s32, v90, 0x8)) * vAC));
            M(s32, v70, 0x14) = vA4;
            v70 = (v70 + 24);
            *(f32 *)v70 = (v80 + (njCos(((M(s32, v90, 0x8)) + 0x8000)) * vAC));
            M(f32, v70, 0x4) = v84;
            M(f32, v70, 0x8) = (v88 + (njSin(((M(s32, v90, 0x8)) + 0x8000)) * vAC));
            M(s32, v70, 0x14) = vA4;
            v70 = (v70 + 24);
            *(f32 *)v70 = (v80 + (njCos(((M(s32, v90, 0x8)) + 0xc000)) * vAC));
            M(f32, v70, 0x4) = v84;
            M(f32, v70, 0x8) = (v88 + (njSin(((M(s32, v90, 0x8)) + 0xc000)) * vAC));
            M(s32, v70, 0x14) = vA4;
            njDrawTexture3DExSetData(((u8 *)v10), 4);
            vA8 = (vA8 + M(f32, v90, 0xc));
            v90 = (v90 + 20);
        }
        v98 = (v98 + 0x2050);
        vA0 = (vA0 + 1);
    }
    njDrawTexture3DExEnd();
}

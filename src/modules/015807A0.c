#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 func_01580080(s32, s32);
extern s32 func_015815E0(s32);
extern s32 func_015816E8();
extern s32 BtlMod158CameraShot();
extern s32 func_01582DA0(s32, s32, s32, s32);
extern s32 func_01583050(s32, s32, s32, s32);
extern s32 func_01583338(s32, s32, s32, s32);
extern s32 func_01583638(s32, s32, s32);
extern s32 func_01583720(s32, s32, s32);
extern s32 func_01583800(s32, s32);
extern f32 func_015838A0(s32, s32);
extern f32 func_01583A78(s32, s32);
extern f32 func_01583C38(s32, s32);
extern f32 func_01583E10(s32, s32);
extern f32 func_01583F30(s32, s32);
extern f32 func_01584050(s32, s32);
extern f32 func_015841F0(s32, s32);
extern f32 func_015842F0(s32, s32);
extern f32 func_01584560(s32, s32);

void FxMod158Update(s32 a0) {
    s32 pad4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20[4];
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        CameraStart(2, 128, M(s32, a0, 0x18), 0);
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_01580080(a0, v8);
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if (M(s32, a0, 0xc) == 30) {
            M(s32, v8, 0x35c) = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]);
            v10 = ((M(s32, v8, 0x35c)) + 0x108);
            *(s32 *)v10 = a0;
            CameraStart(0, 0, M(s32, v8, 0x35c), BtlMod158CameraShot);
            SePlayHeld(0x5fa, ((M(s32, v8, 0x35c)) + 128));
            M(s32, a0, 0x24) = func_015816E8;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        v18 = (v8 + 4);
        M(s32, v8, 0x360) = 0;
        M(s32, v8, 0x364) = 0;
        M(s32, v8, 0x368) = (((s32)(M(f32, v18, 0x24) * 256.0f)) / (M(s32, v18, 0x20)));
        M(s32, v8, 0x36c) = 0;
        M(s32, v8, 0x370) = 0;
        M(s32, v8, 0x374) = 0;
        M(s32, v8, 0x378) = (((s32)(M(f32, v18, 0x44) * 256.0f)) / (M(s32, v18, 0x40)));
        M(s32, v8, 0x37c) = (((s32)(M(f32, v18, 0x4c) * 256.0f)) / (M(s32, v18, 0x48)));
        M(s32, v8, 0x380) = (((s32)(M(f32, v18, 0x54) * 256.0f)) / (M(s32, v18, 0x50)));
        M(s32, v8, 0x3f4) = 0;
        M(s32, v8, 0x3f8) = 0;
        M(s32, v8, 0x3fc) = 0;
        ModelTreeScrollUv(M(s32, v8, 0xcc), 0, ((s16)((s32)((((f32)syRand()) / 32768.0f) * 255.0f))));
        ModelPlistScrollUv(M(s32, M(s32, M(s32, v8, 0xd0), 0x4), 0x4), ((s16)((s32)((((f32)syRand()) / 32768.0f) * 255.0f))), ((s16)((s32)((((f32)syRand()) / 32768.0f) * 255.0f))));
        ModelPlistScrollUv(M(s32, M(s32, M(s32, M(s32, v8, 0xd0), 0x2c), 0x4), 0x4), ((s16)((s32)((((f32)syRand()) / 32768.0f) * 255.0f))), ((s16)((s32)((((f32)syRand()) / 32768.0f) * 255.0f))));
        vC = ((M(s32, v8, 0x35c)) + 128);
        v14 = ((M(s32, v8, 0xcc)) + 8);
        *(f32 *)v14 = *(f32 *)vC;
        M(s32, v14, 0x4) = 0;
        M(f32, v14, 0x8) = M(f32, vC, 0x8);
        v14 = ((M(s32, v8, 0xd0)) + 8);
        *(f32 *)v14 = *(f32 *)vC;
        M(s32, v14, 0x4) = 0;
        M(f32, v14, 0x8) = M(f32, vC, 0x8);
        v14 = ((M(s32, M(s32, v8, 0xd0), 0x2c)) + 8);
        *(f32 *)v14 = *(f32 *)vC;
        M(s32, v14, 0x4) = 0;
        M(f32, v14, 0x8) = M(f32, vC, 0x8);
        v14 = ((M(s32, v8, 0xd4)) + 8);
        *(f32 *)v14 = *(f32 *)vC;
        M(s32, v14, 0x4) = 0;
        M(f32, v14, 0x8) = M(f32, vC, 0x8);
        v10 = 0;
        while (v10 < 4) {
            ((struct { u8 pad[0x384]; struct { f32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = (M(f32, M(s32, v8, 0x35c), 0x80) + (M(f32, v18, 0x68) * (v10 & 1 ? -1.0f : 1.0f)));
            ((struct { u8 pad[0x388]; struct { f32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = 0.2f;
            ((struct { u8 pad[0x38c]; struct { f32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = (M(f32, M(s32, v8, 0x35c), 0x88) + (M(f32, v18, 0x68) * (v10 & 2 ? -1.0f : 1.0f)));
            ((struct { u8 pad[0x390]; struct { f32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = (v10 & 1 ? 0.0f : 1.0f);
            ((struct { u8 pad[0x394]; struct { f32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = (v10 & 2 ? 0.0f : 1.0f);
            ((struct { u8 pad[0x398]; struct { s32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = 0;
            ((struct { u8 pad[0x39c]; struct { s32 a; u8 p[24]; } e[1]; } *)v8)->e[v10].a = 0;
            v10 = (v10 + 1);
        }
        func_01582DA0(v18, (v8 + 0x404), 8, ((M(s32, v8, 0x35c)) + 128));
        func_01583050(v18, (v8 + 0x488), 16, ((M(s32, v8, 0x35c)) + 128));
        func_01583338(v18, (v8 + 0x5cc), 32, ((M(s32, v8, 0x35c)) + 128));
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 5:
        v18 = (v8 + 4);
        M(f32, v8, 0x360) = func_015838A0(v18, M(s32, a0, 0xc));
        if (0.0f < M(f32, v8, 0x360)) {
            M(f32, v8, 0x364) = func_01583A78(v18, M(s32, a0, 0xc));
            ModelTreeScrollUv(M(s32, v8, 0xcc), 0, M(s16, v8, 0x368));
        }
        M(f32, v8, 0x36c) = func_01583C38(v18, M(s32, a0, 0xc));
        if (0.0f < M(f32, v8, 0x36c)) {
            M(f32, v8, 0x370) = func_01583E10(v18, M(s32, a0, 0xc));
            M(f32, v8, 0x374) = func_01583F30(v18, M(s32, a0, 0xc));
            ModelPlistScrollUv(M(s32, M(s32, M(s32, v8, 0xd0), 0x4), 0x4), M(s16, v8, 0x378), M(s16, v8, 0x37c));
            ModelPlistScrollUv(M(s32, M(s32, M(s32, M(s32, v8, 0xd0), 0x2c), 0x4), 0x4), 0, M(s16, v8, 0x380));
        }
        M(f32, v8, 0x3f4) = func_01584050(v18, M(s32, a0, 0xc));
        M(f32, v8, 0x3f8) = func_015841F0(v18, M(s32, a0, 0xc));
        if (0.0f < M(f32, v8, 0x3f8)) {
            M(f32, v8, 0x3fc) = func_015842F0(v18, M(s32, a0, 0xc));
        }
        M(s32, v8, 0x484) = func_01583638(v18, (v8 + 0x404), 8);
        M(s32, v8, 0x5c8) = func_01583720(v18, (v8 + 0x488), 16);
        M(f32, v8, 0x400) = func_01584560(v18, M(s32, a0, 0xc));
        if (0.0f < M(f32, v8, 0x400)) {
            func_01583800((v8 + 0x5cc), 32);
        }
        if (M(s32, a0, 0xc) == 40) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (M(s32, a0, 0xc) == 72) {
            *(Block12 *)((u8 *)v20) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
            v20[1] = 1.5e+02f;
            SePlayHeld(0x5fd, ((u8 *)v20));
        }
        if (M(s32, a0, 0xc) == 132) {
            *(Block12 *)((u8 *)v20) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 128);
            v20[1] = 1.5e+02f;
            SePlayHeld(0x5fe, ((u8 *)v20));
        }
        if (M(s32, a0, 0xc) == M(s32, v18, 0xc0)) {
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            BtlFadeStart(1, 0xc0c0c0c0, 0xc0c0c0, 64);
            BtlCamShakeStart(64, 1e+01f, 0.0f, 1e+01f, 0.0f, 0);
            SePlayEx(0x5fb, 8, 32, 0);
            SePlayEx(0x5fc, 8, 223, 0);
            M(s32, *(s32 *)btlCameraShotPtr, 0x8)++;
        }
        if (M(s32, a0, 0xc) == M(s32, v18, 0xc4)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 6:
        func_015815E0(a0);
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}

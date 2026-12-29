#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern s32 func_01510608(s32, s32);
extern s32 func_015108A0(s32);
extern s32 func_015110C8();
extern s32 BtlMod151CameraShot();
extern s32 FxMod151Spawn(s32, s32);
extern s32 func_015114E8(s32);
extern s32 func_01512050(s32);
extern s32 func_01512508(s32);
extern s32 func_01512F88(s32);

void FxMod151Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, *(s32 *)btlCameraShotPtr, 0x10) = a0;
        CameraStart(0, 120, 0, BtlMod151CameraShot);
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01510608(a0, v4);
        if (!(M(s32, v4, 0x14) || !(M(s32, a0, 0xc) < 33))) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 3, 1.0f);
        } else if (!(*(s32 *)v4)) {
            M(s32, a0, 0x24) = func_015110C8;
            func_01512508(v4);
            M(s32, a0, 0x8) = 16;
            if (!(M(s32, v4, 0x14))) {
                SePlayHeld(0x5cc, 0);
            }
        }
        break;
    case 16:
        if (M(s32, v4, 0x37e0) == 10) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8) = 32;
        }
        break;
    case 32:
        break;
    case 33:
        M(s32, v4, 0x37e0)++;
        if (!(M(s32, v4, 0x14))) {
            SePlayHeld(0x5c8, 0);
        } else {
            SePlayHeld(0x5b9, 0);
        }
        v8 = 0;
        while (v8 < 12) {
            if (((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v8].a >= 0) {
                ((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 8;
                if (!(M(s32, v4, 0x14))) {
                    ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = ((s32)((((f32)(syRand())) / 32768.0f) * 64.0f));
                } else {
                    ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 0;
                }
            } else {
                ((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = -1;
            }
            v8 = (v8 + 1);
        }
        M(s32, a0, 0x8)++;
    case 34:
        vC = 1;
        v8 = 0;
        while (v8 < 12) {
            if (((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[v8].a > 0) {
                if (((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v8].a <= 0) {
                    FxMod151Spawn(v4, v8);
                    ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v8].a = 8;
                    ((struct { u8 pad[120]; struct { s32 a; } e[1]; } *)v4)->e[v8].a--;
                }
                ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v8].a--;
                vC = 0;
            }
            v8 = (v8 + 1);
        }
        if (vC) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 35:
        if (M(s32, a0, 0xc) >= 80) {
            BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 36:
        if (!(M(s32, v4, 0x14) || !(M(s32, a0, 0xc) < 32))) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 3, 1.0f);
        } else {
            BtlUnitsSetSpeed(0, 7, 1.0f);
            M(s32, a0, 0x24) = 0;
            M(s32, a0, 0x8) = 48;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 48:
        if (M(s32, a0, 0xc) >= 3) {
            *(s32 *)a0 = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            func_015108A0(a0);
            return;
        }
        break;
    }
    func_015114E8(v4);
    func_01512050(v4);
    func_01512F88(v4);
}

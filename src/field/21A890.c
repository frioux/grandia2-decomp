#include "common.h"
#include "slots.h"

extern s16 D_0023AF1C;
extern f32 D_0023AF38;
extern f32 D_0023AF40;
extern f32 D_0023AF44;
extern f32 D_0023AF48;
extern s32 FogIsOn(void);

void func_0021A890(s32 arg0, s32 arg1) {
    s32 flags = D_0023AF1C;

    if (flags & 8) {
        njPopMatrixEx();
    }
    if (flags & 0x20) {
        if (FogIsOn() != 0) {
            njFogEnable();
        }
        if (arg1 != 0) {
            njCnkSetGaMultiAmbient(D_0023AF38 * D_0023AF40, D_0023AF38 * D_0023AF44, D_0023AF38 * D_0023AF48);
        }
    }
}

extern s16 D_0023AF1E;
extern s16 D_0023AF20;
extern s8 D_0023AF17;
extern s8 D_0023AF18;
extern s8 D_0023AF19;
extern s32 D_0023AFE8;
extern void func_0021AC10(s32);

void func_0021A940(void *obj, s32 keep) {
    s32 flags = (s16)*(u16 *)&D_0023AF1C;

    if (flags & 8) {
        {
            u32 flat = flags & 0x10;

            func_0021AC10(flat > 0);
        }
    }
    if (flags & 4) {
        func_0025DD50(0);
    }
    if (flags & 0x300) {
        D_0023AF19 = (((flags >> 8) & 3) - 1) << 1;
    }
    if (flags & 0x20) {
        switch (D_0023AF19 >> 1) {
        case 0:
            njCnkSetEasyLightIntensity(0.0f, 1.0f);
            njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
            break;
        case 1:
            njCnkSetSimpleLight(0.0f, 0.0f, 0.0f);
            njCnkSetSimpleLightIntensity(0.0f, 1.0f);
            njCnkSetSimpleLightColor(1.0f, 1.0f, 1.0f);
            break;
        case 2:
            njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
            njCnkSetGaMultiLightSwitch(0, 0);
            njCnkSetGaMultiSpotLightSwitch(0, 0);
            break;
        }
        D_0023AF19 &= 6;
        njFogDisable();
        D_0023AFE8 = 0;
    } else if (flags & 0x40) {
        if (keep != 0) {
            njCnkSetGaMultiLightSwitch(0, 0);
            njCnkSetGaMultiSpotLightSwitch(0, 0);
            D_0023AF19 = 4;
        } else {
            njCnkSetEasyLightIntensity(0.0f, D_0023AF38);
            njCnkSetEasyLightColor(D_0023AF40, D_0023AF44, D_0023AF48);
            D_0023AF19 = 0;
        }
        D_0023AFE8 = 0;
    } else {
        if (flags & 0xC00) {
            s32 mode = (flags >> 10) & 2;

            D_0023AF18 = mode;
            if (mode != 0) {
                D_0023AF19 |= 1;
            }
        }
        if (flags & 0x3000) {
            D_0023AF1E = (flags >> 12) & 3;
            D_0023AF17 = 1;
        }
        if (flags & 0xC000) {
            D_0023AF20 = (flags >> 14) & 3;
        }
    }
}

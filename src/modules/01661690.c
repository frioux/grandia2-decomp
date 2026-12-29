#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01661690(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    ModelTreeScrollUv(M(s32, a1, 0xc), 0, 2);
    switch (M(s32, a1, 0x38)) {
    case 0:
        M(f32, a1, 0x40) = 1.0f;
        break;
    case 1:
        M(s32, a1, 0x3c) = 0;
        M(s32, a1, 0x38)++;
    case 2:
        if (M(s32, a1, 0x3c) < 61) {
            M(f32, a1, 0x40) = (1.0f - (((f32)(M(s32, a1, 0x3c))) / 6e+01f));
        } else {
            M(s32, a1, 0x40) = 0;
            M(s32, a1, 0x38)++;
        }
        break;
    case 3:
        break;
    case 4:
        M(s32, a1, 0x3c) = 0;
        M(s32, a1, 0x38)++;
    case 5:
        if (M(s32, a1, 0x3c) < 21) {
            M(f32, a1, 0x40) = (((f32)(M(s32, a1, 0x3c))) / 2e+01f);
        } else {
            M(f32, a1, 0x40) = 1.0f;
        }
        break;
    }
    M(s32, a1, 0x3c)++;
    BtlUnitsSetSpeed(M(s32, a0, 0x18), 7, M(f32, a1, 0x40));
    BtlUnitsSetSpeed(M(s32, a0, 0x18), 2, 1.0f);
    v8 = (a1 + 68);
    switch (*(s32 *)v8) {
    case 0:
        break;
    case 1:
        M(s32, v8, 0x4) = 0;
        M(f32, v8, 0x8) = 1.0f;
        M(s32, v8, 0xc) = 0;
        (*(s32 *)v8)++;
    case 2:
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.016666668f);
        M(f32, v8, 0xc) = (njSin((((M(s32, v8, 0x4)) * 0x4000) / 60)) * 4.0f);
        M(s32, v8, 0x4)++;
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    vC = (a1 + 84);
    while ((u32)(a1 + 180) > vC) {
        switch (*(s32 *)vC) {
        case 0:
            break;
        case 1:
            M(s32, vC, 0x4) = 0;
            M(s32, vC, 0x10) = 0;
            M(s32, vC, 0x14) = 0;
            (*(s32 *)vC)++;
        case 2:
            if (M(s32, vC, 0x4) < 181) {
                M(s32, vC, 0xc) = ((s32)(((f32)(M(s32, vC, 0x1c))) * njSin((((M(s32, vC, 0x4)) * 0x4000) / 180))));
            } else {
                M(s32, vC, 0xc) = M(s32, vC, 0x1c);
            }
            if (M(s32, vC, 0x4) <= M(s32, vC, 0x20)) {
                M(f32, vC, 0x10) = ((((f32)(M(s32, vC, 0x20))) / ((f32)(M(s32, vC, 0x4)))) * 4.0f);
            } else if (M(s32, vC, 0x4) <= M(s32, vC, 0x24)) {
                v1C = ((4.0f - M(f32, vC, 0x28)) * 0.5f);
                v20 = ((M(f32, vC, 0x28) + 4.0f) * 0.5f);
                M(f32, vC, 0x10) = ((njCos(((((M(s32, vC, 0x4)) - (M(s32, vC, 0x20))) * 0x8000) / ((M(s32, vC, 0x24)) - (M(s32, vC, 0x20))))) * v1C) + v20);
            } else {
                M(f32, vC, 0x10) = M(f32, vC, 0x28);
            }
            if (M(s32, vC, 0x4) <= M(s32, vC, 0x2c)) {
                M(f32, vC, 0x14) = (njSin((((M(s32, vC, 0x4)) * 0x4000) / (M(s32, vC, 0x2c)))) * 4.0f);
            } else {
                M(f32, vC, 0x14) = 4.0f;
            }
            if (M(s32, vC, 0x4) < 53) {
                M(f32, vC, 0x18) = 1.0f;
            } else if (M(s32, vC, 0x4) < 181) {
                M(f32, vC, 0x18) = njCos((((M(s32, vC, 0x4)) - 52) * 128));
            } else {
                *(s32 *)vC = 0;
            }
            M(s32, vC, 0x4)++;
            break;
        }
        vC = (vC + 48);
    }
    v10 = (a1 + 180);
    switch (*(s32 *)v10) {
    case 0:
        break;
    case 1:
        M(s32, v10, 0x4) = 0;
        M(s32, v10, 0x8) = 0;
        (*(s32 *)v10)++;
    case 2:
        if (M(s32, v10, 0x4) < 41) {
            M(f32, v10, 0x8) = (((f32)(M(s32, v10, 0x4))) / 4e+01f);
        } else if (M(s32, v10, 0x4) < 253) {
            M(f32, v10, 0x8) = 1.0f;
        } else if (M(s32, v10, 0x4) < 0x111) {
            M(f32, v10, 0x8) = ((njCos(((((M(s32, v10, 0x4)) - 252) * 0x8000) / 20)) * 0.5f) + 0.5f);
        } else {
            *(s32 *)v10 = 0;
        }
        M(s32, v10, 0x4)++;
        break;
    }
    v14 = (a1 + 0x120);
    switch (*(s32 *)v14) {
    case 0:
        break;
    case 1:
        M(s32, v14, 0x4) = 0;
        (*(s32 *)v14)++;
    case 2:
        if (M(s32, v14, 0x4) < 0x111) {
            M(f32, v14, 0x8) = 1.0f;
        } else if (M(s32, v14, 0x4) < 0x125) {
            M(f32, v14, 0x8) = ((njCos(((((M(s32, v14, 0x4)) - 0x110) * 0x8000) / 20)) * 0.5f) + 0.5f);
        } else {
            M(s32, v14, 0x8) = 0;
            *(s32 *)v14 = 0;
        }
        switch (M(s32, v14, 0x4)) {
        case 20:
            M(s32, v14, 0xc) = 0;
            break;
        case 40:
            M(s32, v14, 0x79c) = M(s32, v14, 0x7f4) = M(s32, v14, 0x84c) = 0;
            break;
        case 52:
            M(s32, v14, 0x64) = M(s32, v14, 0x2cc) = M(s32, v14, 0x534) = 0;
            break;
        case 90:
            M(s32, v14, 0xbc) = M(s32, v14, 0x114) = M(s32, v14, 0x324) = M(s32, v14, 0x37c) = M(s32, v14, 0x58c) = M(s32, v14, 0x5e4) = 0;
            break;
        case 120:
            M(s32, v14, 0x16c) = M(s32, v14, 0x1c4) = M(s32, v14, 0x3d4) = M(s32, v14, 0x42c) = M(s32, v14, 0x63c) = M(s32, v14, 0x694) = 0;
            break;
        case 140:
            M(s32, v14, 0x21c) = M(s32, v14, 0x274) = M(s32, v14, 0x484) = M(s32, v14, 0x4dc) = M(s32, v14, 0x6ec) = M(s32, v14, 0x744) = 0;
            break;
        }
        v24 = (v14 + 12);
        v28 = (v14 + 0x8a4);
        while ((u32)v24 < v28) {
            if (*(s32 *)v24 >= 0) {
                if (*(s32 *)v24 <= M(s32, v24, 0x8)) {
                    M(f32, v24, 0x4) = ((njCos((((*(s32 *)v24) * 0x8000) / (M(s32, v24, 0x8)))) * -0.5f) + 0.5f);
                } else {
                    M(f32, v24, 0x4) = 1.0f;
                }
                if (*(s32 *)v24 <= M(s32, v24, 0x10)) {
                    M(f32, v24, 0xc) = ((njCos((((*(s32 *)v24) * 0x8000) / (M(s32, v24, 0x10)))) * -0.5f) + 0.5f);
                } else {
                    M(f32, v24, 0xc) = 1.0f;
                    *(s32 *)v24 = -2;
                }
                (*(s32 *)v24)++;
            }
            v24 = (v24 + 88);
        }
        M(s32, v14, 0x4)++;
        break;
    }
    v18 = (a1 + 0x9c4);
    switch (*(s32 *)v18) {
    case 0:
        break;
    case 1:
        M(s32, v18, 0x4) = 0;
        M(f32, v18, 0x8) = 0.5f;
        (*(s32 *)v18)++;
    case 2:
        if (M(s32, v18, 0x4) < 11) {
            M(f32, v18, 0x8) = ((njSin((((M(s32, v18, 0x4)) * 0x4000) / 10)) * 0.5f) + 0.5f);
        } else if (M(s32, v18, 0x4) < 41) {
            M(f32, v18, 0x8) = 1.0f;
        } else if (M(s32, v18, 0x4) < 61) {
            M(f32, v18, 0x8) = njCos(((((M(s32, v18, 0x4)) - 40) * 0x4000) / 20));
        } else {
            *(s32 *)v18 = 0;
        }
        v28 = (v18 + 12);
        v24 = (v18 + 0x70c);
        while ((u32)v28 < v24) {
            M(f32, v28, 0x4) = (M(f32, v28, 0x4) + M(f32, v28, 0x10));
            M(f32, v28, 0x8) = (M(f32, v28, 0x8) + M(f32, v28, 0x14));
            M(f32, v28, 0xc) = (M(f32, v28, 0xc) + M(f32, v28, 0x18));
            v28 = (v28 + 28);
        }
        M(s32, v18, 0x4)++;
        break;
    }
}

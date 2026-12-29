#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_016B24F8(s32);
extern s32 func_016B2738(s32);
extern s32 func_016B2A18(s32);
extern s32 func_016B2D50(s32);

void func_016B13D0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x40];
    u8 v60[0x40];
    u8 vA0[0x40];
    s32 vE0;
    s32 padE4;
    s32 padE8;
    s32 padEC;
    u8 vF0[0x40];
    f32 v130[4];
    f32 v140[4];
    s32 v150;
    s32 v154;
    s32 v158;
    f32 v15C;
    switch (*(s32 *)a1) {
    case 0:
        (*(s32 *)a1)++;
        break;
    case 1:
        break;
    case 10:
        v154 = (a1 + 0x10b8);
        v150 = (a1 + 0x8d8);
        while ((u32)v150 < v154) {
            M(s32, v150, 0x70) = 21;
            v150 = (v150 + 168);
        }
        M(s32, a1, 0x4) = 0;
        (*(s32 *)a1)++;
    case 11:
        if (M(s32, a1, 0x4) < 31) {
            M(s32, a1, 0xe4) = ((s32)(njCos((((M(s32, a1, 0x4)) * 0x10000) / 60)) * 54.0f));
        }
        if (M(s32, a1, 0x4) == 30) {
            M(s32, a1, 0xe8) = 1;
            (*(s32 *)a1)++;
        }
        break;
    case 20:
        M(s32, a1, 0x4) = 0;
        (*(s32 *)a1)++;
    case 21:
        if (M(s32, a1, 0x4) < 31) {
            M(s32, a1, 0xe4) = ((s32)(((njCos((((M(s32, a1, 0x4)) * 0x10000) / 60)) * -0.5f) - 0.5f) * 54.0f));
        }
        if (M(s32, a1, 0x4) == 30) {
            M(s32, a1, 0x4) = 0;
            (*(s32 *)a1)++;
        }
        break;
    case 22:
        if (M(s32, a1, 0x4) == 30) {
            *(s32 *)a1 = 30;
        }
        break;
    case 30:
        SePlayHeld(0x683, 0);
        M(s32, a1, 0x4) = 0;
        (*(s32 *)a1)++;
        break;
    case 31:
        M(f32, a1, 0xd0) = ((f32)(((double)(M(f32, a1, 0xd0))) + 0.4));
        M(f32, a1, 0xcc) = (M(f32, a1, 0xcc) - M(f32, a1, 0xd0));
        if (M(s32, a1, 0x4) == 60) {
            v158 = (a1 + 0x8d8);
            v154 = (a1 + 248);
            v150 = (a1 + 0x8d8);
            while ((u32)v154 < v158) {
                M(s32, v154, 0x70) = 31;
                M(s32, v150, 0x70) = 31;
                v154 = (v154 + 168);
                v150 = (v150 + 168);
            }
            M(s32, a1, 0x1128)++;
        }
        if (M(s32, a1, 0x4) == 120) {
            M(s32, a0, 0x8)++;
        }
        break;
    }
    njUnitMatrix(((u8 *)vA0));
    switch (M(s32, a1, 0xe8)) {
    case 0:
        goto L421;
    case 1:
        M(s32, a1, 0xec) = 0;
        M(s32, a1, 0xe8)++;
    case 2:
        if (M(s32, a1, 0xec) < 61) {
            v15C = ((njCos((((M(s32, a1, 0xec)) * 0x10000) / 120)) * -0.5f) + 0.5f);
            njRotateX(((u8 *)vA0), ((s32)(v15C * 3276.0f)));
            if (M(s32, a1, 0xec) == 60) {
                M(s32, a1, 0xec) = 0;
                M(s32, a1, 0xe8) = 11;
            }
        }
        goto L421;
    case 11:
        njRotateX(((u8 *)vA0), 0xccc);
        if (M(s32, a1, 0xec) == 120) {
            *(s32 *)a1 = 20;
            M(s32, a1, 0xec) = 0;
            M(s32, a1, 0xe8)++;
        }
        goto L421;
    case 12:
        if (M(s32, a1, 0xec) < 51) {
            v15C = (1.0f - ((njCos((((M(s32, a1, 0xec)) * 0x10000) / 100)) * -0.5f) + 0.5f));
            njRotateX(((u8 *)vA0), ((s32)(v15C * 3276.0f)));
            if (M(s32, a1, 0xec) == 50) {
                M(s32, a1, 0xe8) = 0;
            }
        }
        goto L421;
        L421:;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    default:
        M(s32, a1, 0xd8) = ((M(s32, a1, 0xd8)) + (M(s32, a1, 0xdc)));
        M(s32, a1, 0xe0) = ((M(s32, a1, 0xe0)) + (M(s32, a1, 0xe4)));
        M(s32, a1, 0xf0) = ((M(s32, a1, 0xf0)) + (M(s32, a1, 0xf4)));
        njUnitMatrix(((u8 *)v20));
        njTranslate(((u8 *)v20), M(f32, a1, 0xc4), 0.3f, M(f32, a1, 0xc8));
        njSetMatrix(((u8 *)v60), ((u8 *)v20));
        njRotateY(((u8 *)v20), M(s32, a1, 0xd8));
        njRotateY(((u8 *)v60), M(s32, a1, 0xe0));
        v14 = 0;
        while (v14 < 2) {
            switch (v14) {
            case 0:
                vC = (a1 + 248);
                v10 = (a1 + 0x8d8);
                vE0 = ((u8 *)v20);
                goto loop;
            case 1:
                vC = (a1 + 0x8d8);
                v10 = (a1 + 0x10b8);
                vE0 = ((u8 *)v60);
                goto loop;
            loop: /* matching quirk: the loop over the quads is inside the switch */
            default:
                if ((u32)vC >= v10) break;
                M(s32, vC, 0x74)++;
                M(s32, vC, 0x7c)++;
                switch (M(s32, vC, 0x70)) {
                case 0:
                    break;
                case 1:
                    M(s32, vC, 0x78) = 0;
                    M(s32, vC, 0x70)++;
                case 2:
                    func_016B24F8(vC);
                    break;
                case 11:
                    M(s32, vC, 0x78) = 0;
                    M(s32, vC, 0x70)++;
                case 12:
                    if (func_016B2738(vC)) {
                        *(s32 *)a1 = 10;
                    }
                    break;
                case 21:
                    M(s32, vC, 0x78) = 0;
                    M(s32, vC, 0x70)++;
                case 22:
                    func_016B2A18(vC);
                    break;
                case 31:
                    M(s32, vC, 0x78) = 0;
                    M(s32, vC, 0x70)++;
                case 32:
                    func_016B2D50(vC);
                    break;
                }
                if ((M(s32, vC, 0x80)) & 1) {
                    v140[1] = 0;
                } else {
                    v130[0] = (njCos(((M(s32, vC, 0x88)) + (M(s32, a1, 0xf0)))) * M(f32, a1, 0xcc));
                    *(s32 *)&v130[1] = 0;
                    v130[2] = (njSin(((M(s32, vC, 0x88)) + (M(s32, a1, 0xf0)))) * M(f32, a1, 0xcc));
                    njCalcPoint(((u8 *)vA0), ((u8 *)v130), ((u8 *)v140));
                    M(f32, vC, 0x8c) = M(f32, a1, 0xcc);
                    M(f32, vC, 0x90) = (M(f32, vC, 0x90) + (((M(f32, a1, 0xcc) * M(f32, a1, 0xcc)) / ((M(f32, a1, 0xd4) * M(f32, a1, 0xd4)) / 6e+01f)) - 6e+01f));
                }
                njSetMatrix(((u8 *)vF0), vE0);
                njRotateY(((u8 *)vF0), M(s32, vC, 0x88));
                njTranslate(((u8 *)vF0), M(f32, vC, 0x8c), (M(f32, vC, 0x90) + v140[1]), M(f32, vC, 0x94));
                njRotateZ(((u8 *)vF0), M(s32, vC, 0xa0));
                v8 = vC;
                njCalcPoint(((u8 *)vF0), (a1 + 148), v8);
                v8 = (v8 + 28);
                njCalcPoint(((u8 *)vF0), (a1 + 160), v8);
                v8 = (v8 + 28);
                njCalcPoint(((u8 *)vF0), (a1 + 172), v8);
                v8 = (v8 + 28);
                njCalcPoint(((u8 *)vF0), (a1 + 184), v8);
                vC = (vC + 168);
                goto loop;
            }
            v14 = (v14 + 1);
        }
        v158 = (a1 + 0x10b8);
        M(s32, v158, 0x74)++;
        M(s32, v158, 0x90) = ((M(s32, v158, 0x90)) + (M(s32, v158, 0x94)));
        switch (M(s32, v158, 0x70)) {
        case 0:
            M(s32, v158, 0x74) = 0;
            break;
        case 1:
            if (M(s32, v158, 0x74) < 31) {
                M(s32, v158, 0x84) = (((u32)(((njCos((((M(s32, v158, 0x74)) * 0x8000) / 30)) * -0.5f) + 0.5f) * 255.0f)) * 0x1010101);
            } else {
                M(s32, v158, 0x70)++;
            }
            break;
        case 2:
            M(s32, v158, 0x74) = 0;
            break;
        case 3:
            if (M(s32, v158, 0x74) < 31) {
                M(s32, v158, 0x84) = (((u32)(((njCos((((M(s32, v158, 0x74)) * 0x8000) / 30)) * 0.5f) + 0.5f) * 255.0f)) * 0x1010101);
            } else {
                M(s32, v158, 0x84) = 0;
                M(s32, v158, 0x70) = 0;
            }
            break;
        }
    }
    v154 = v158;
    *(f32 *)v154 = (M(f32, v158, 0x78) + (njCos(M(s32, v158, 0x90)) * M(f32, v158, 0x8c)));
    M(f32, v154, 0x8) = (M(f32, v158, 0x80) + (njSin(M(s32, v158, 0x90)) * M(f32, v158, 0x8c)));
    M(s32, v154, 0x14) = M(s32, v158, 0x84);
    M(s32, v154, 0x18) = M(s32, v158, 0x88);
    v154 = (v154 + 28);
    *(f32 *)v154 = (M(f32, v158, 0x78) + (njCos(((M(s32, v158, 0x90)) + 0xc000)) * M(f32, v158, 0x8c)));
    M(f32, v154, 0x8) = (M(f32, v158, 0x80) + (njSin(((M(s32, v158, 0x90)) + 0xc000)) * M(f32, v158, 0x8c)));
    M(s32, v154, 0x14) = M(s32, v158, 0x84);
    M(s32, v154, 0x18) = M(s32, v158, 0x88);
    v154 = (v154 + 28);
    *(f32 *)v154 = (M(f32, v158, 0x78) + (njCos(((M(s32, v158, 0x90)) + 0x4000)) * M(f32, v158, 0x8c)));
    M(f32, v154, 0x8) = (M(f32, v158, 0x80) + (njSin(((M(s32, v158, 0x90)) + 0x4000)) * M(f32, v158, 0x8c)));
    M(s32, v154, 0x14) = M(s32, v158, 0x84);
    M(s32, v154, 0x18) = M(s32, v158, 0x88);
    v154 = (v154 + 28);
    *(f32 *)v154 = (M(f32, v158, 0x78) + (njCos(((M(s32, v158, 0x90)) + 0x8000)) * M(f32, v158, 0x8c)));
    M(f32, v154, 0x8) = (M(f32, v158, 0x80) + (njSin(((M(s32, v158, 0x90)) + 0x8000)) * M(f32, v158, 0x8c)));
    M(s32, v154, 0x14) = M(s32, v158, 0x84);
    M(s32, v154, 0x18) = M(s32, v158, 0x88);
}

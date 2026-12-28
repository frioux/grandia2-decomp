#include "common.h"

typedef struct {
    u8 unk0[0xC8];
    f32 evade;
    u8 unkCC[8];
    s32 unkD4;
    s32 unkD8;
    u8 unkDC[0x44];
    s32 unk120;
} Sheet;

typedef struct {
    s32 index;
    u8 unk4[0x60];
    s32 flags;
} Actor;

extern f32 D_00165E48[];
extern s32 D_00165E78[];
extern f32 D_00165EA8[];
extern f32 D_00165ED8[];
extern s32 D_00165F08[];
extern s32 D_00165F38[];
extern s32 D_00165F68[];
extern s32 D_00165F98[];
extern s32 D_00165FC8[];
extern f32 D_00165FF8[];
extern f32 D_00166028[];
extern f32 D_00166058[];
extern f32 D_00166088[];
extern f32 D_001660E8[];

void func_0014A140(Actor *actor, Sheet *sheet, s32 ability) {
    if (ability < 0x1F) {
        return;
    }
    if (ability < 0x29) {
        D_00165EA8[actor->index] += (ability - 0x1E) * 0.1f;
    } else if (ability < 0x33) {
        D_00165ED8[actor->index] += (ability - 0x28) * 0.1f;
    } else if (ability < 0x38) {
        D_00165F08[actor->index] += ability - 0x32;
    } else if (ability < 0x3D) {
        D_00165F38[actor->index] += (ability - 0x37) * 20;
    } else if (ability < 0x47) {
        switch (ability) {
        case 0x3D:
            D_00165F68[actor->index]++;
            break;
        case 0x3E:
            D_00165F98[actor->index]++;
            break;
        }
    } else if (ability < 0x4C) {
        actor->flags |= 0x100;
        sheet->unkD4 += (ability - 0x46) * 5;
        sheet->unkD8 += (ability - 0x46) * 15;
    } else if (ability < 0x51) {
        sheet->unkD4 += (ability - 0x4B) * 5;
        sheet->unkD8 += (ability - 0x4B) * 15;
    } else if (ability < 0x56) {
        D_00165E48[actor->index] -= (ability - 0x50) * 0.2f;
        if (D_00165E48[actor->index] < 0.0f) {
            D_00165E48[actor->index] = 0.0f;
        }
    } else if (ability < 0x5B) {
        D_00165E78[actor->index] += ability - 0x55;
    } else if (ability < 0x60) {
        D_00165FC8[actor->index] += (ability - 0x5A) * 50;
    } else if (ability < 0x65) {
        D_00165FF8[actor->index] += (ability - 0x5F) * 0.01f;
    } else if (ability < 0x6A) {
        D_00166028[actor->index] -= (ability - 0x64) * 0.05f;
        if (D_00166028[actor->index] < 0.0f) {
            D_00166028[actor->index] = 0.0f;
        }
    } else if (ability < 0x6F) {
        D_00166058[actor->index] -= (ability - 0x69) * 0.05f;
        if (D_00166058[actor->index] < 0.0f) {
            D_00166058[actor->index] = 0.0f;
        }
    } else if (ability < 0x74) {
        D_00166088[actor->index] += (ability - 0x6E) * 0.1f;
    } else if ((u32)(ability - 0x7E) < 5) {
        D_001660E8[actor->index] += (ability - 0x7D) * 0.01f;
    } else {
        switch (ability) {
        case 0x74:
            sheet->unk120++;
            break;
        case 0x75:
            sheet->unk120 += 2;
            break;
        case 0x76:
            actor->flags |= 0x200;
            break;
        case 0x77:
            sheet->evade = 0.0f;
            break;
        case 0x79:
            actor->flags |= 0x400;
            break;
        case 0x7A:
            actor->flags |= 0x800;
            break;
        }
    }
}

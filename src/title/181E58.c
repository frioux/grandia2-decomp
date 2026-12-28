#include "common.h"

typedef struct {
    u8 unk0[8];
    s32 unk8;
    u8 unkC[4];
    u32 pressed;
} Pad;

extern Pad *D_00187C6C;
extern s8 D_00187C18;
extern s32 D_00187C1C;
extern u8 D_00187C20;
extern s32 D_00187C24;
extern s32 D_00187C28;
extern s32 func_00179B70(s16 arg0);
extern s32 func_00179CD8(s32 mode);

void func_00181E58(void) {
    switch (D_00187C6C->pressed) {
    case 4:
    case 8:
        func_00179B70(2);
        switch (D_00187C1C) {
        case 0:
            D_00187C18 = -1;
            D_00187C20 |= 0xF0;
            func_00179CD8(1);
            if (D_00187C28 != 0) {
                D_00187C24 = 0;
                if (D_00187C6C->unk8 & 0x200) {
                    D_00187C24 = 0x100000;
                }
            } else {
                D_00187C24 = 0x100000;
            }
            break;
        case 1:
            D_00187C20 = 5;
            func_00179CD8(1);
            break;
        case 2:
            D_00187C1C = 0;
            D_00187C20 = 2;
            break;
        }
        break;
    case 0x10:
        func_00179B70(1);
        if (D_00187C1C != 0) {
            D_00187C1C--;
        }
        break;
    case 0x20:
        func_00179B70(1);
        if (D_00187C28 == 1) {
            if (D_00187C1C < 2) {
                D_00187C1C++;
            }
        } else {
            if (D_00187C1C <= 0) {
                D_00187C1C++;
            }
        }
        break;
    }
}

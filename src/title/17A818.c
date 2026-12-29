#include "common.h"

typedef struct {
    u8 unk0[2];
    u16 unk2;
    s32 unk4;
    u8 unk8[0x44];
    s32 state;
    u8 unk50[0xC];
} Card17A818;

extern u32 D_00187B38;
extern Card17A818 *D_00187B28;
extern s32 D_00187CB8;
extern s32 D_0018EF8C;
extern Card17A818 *func_00179FA8(s32);
extern void func_0017AA10(s32, u8 *);

void func_0017A818(s32 port, s32 index) {
    u8 name[0x20];
    Card17A818 *card;
    s32 value;

    D_0018EF8C++;
    card = func_00179FA8(port);
    switch (D_00187B38) {
    case 2:
    case 3:
    case 4:
    case 5:
        value = 3; /* matching quirk */
        **(s32 **)0x104010 = value;
__asm__ volatile("" : : : "$2");
        if ((*(s32 (**)(s32))0x1002A0)(port) == 0) {
            if (card->unk4 == 0) {
                **(s32 **)0x104010 = 2;
            } else {
                **(s32 **)0x104010 = 1;
            }
            D_0018EF8C = 0;
        }
        break;
    case 1:
    case 6:
        if (**(s32 **)0x104010 != 0) {
            if (D_00187B28[port].state != 1 || D_00187B28[port].unk2 != D_00187B28[port].state) {
                **(s32 **)0x104010 = 0;
            }
        }
        break;
    }
    value = **(s32 **)0x104010;
    if ((u32)(value - 1) < 2 && D_0018EF8C >= 0xF) {
        **(s32 **)0x104010 = 0;
    }
    switch (D_00187B38) {
    case 0:
        if (card->state != 0) {
            D_00187B38 = 1;
        }
        break;
    case 1:
        func_0017AA10(index & 0xFF, name);
        if (card->state == 0) {
            D_00187B38 = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if ((*(s32 (**)(s32))0x1002A0)(port) == 0) {
            D_00187B38 = 6;
        }
        break;
    case 6:
        if (D_00187CB8 == 1) {
            D_00187CB8 = 2;
        }
        break;
    }
}

/* Parked: score 1315 (permuter). 4 bytes short; the store order of the two boxes and the float zeros differ. */
#include "common.h"

typedef struct  {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x19C];
    s32 unk1E8;
    u8 unk1EC[0x254 - 0x1EC];
} Unit;
typedef struct  {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 unk10;
    f32 unk14;
    s32 unk18;
    u32 colors[4];
} Box;
typedef struct  {
    s32 state;
    u8 unk4[4];
    s32 unk8;
    u8 unkC[8];
    s32 unk14;
    u8 unk18[4];
    s32 step;
    u8 unk20[4];
    s32 count;
    s32 unk28[4];
    f32 marks[4];
    s32 choice;
    Box boxes[2];
} Menu;
typedef struct  {
    u8 unk0[0x23];
    u8 options;
} Flags;
extern Flags D_00164F50;
extern Unit D_00161B18[];
extern Menu *D_00170420;
extern void *func_0010F410(s32);

void func_00143348(void) {
    Menu *menu;
    Box *box;
    s32 count;
    s32 i;
    D_00170420 = func_0010F410(0xA4);
    menu = D_00170420;
    menu->unk8 = 0xFF;
    menu->unk14 = 1;
    menu->state = 0;
    for (i = 0; i < 4; i++) {
        menu->unk28[i] = D_00161B18[i].unk1E8;
    }
    for (count = 0; count < 4; count++) {
        if (D_00161B18[count].state == 0) {
            break;
        }
    }
    menu->count = count;
    menu->choice = D_00164F50.options & 0xF;
    menu->marks[1] = (menu->marks[2] = (menu->marks[3] = (menu->marks[0] = 0.0f)));
    box = &menu->boxes[0];
    if (menu->choice == 0) {
        for (i = 0; i < count; i++) {
            menu->marks[i] = 1.0f;
        }
        menu->step = 3;
        box->height = ((count * 36.0f) + 6.0f) + 90.0f;
    } else {
        menu->step = 0;
        box->height = 90.0f;
    }
    box->width = 240.0f;
    box->x = 40.0f;
    box->unk14 = -2.0f;
    box->colors[0] = (box->colors[1] = 0xE0000020);
    box->colors[2] = (box->colors[3] = 0xA04020A0);
    box->y = 144.0f;
    box->unk10 = 0;
    box = &menu->boxes[1];
    box->unk18 = 0;
    box->width = 272.0f;
    box->colors[2] = 0xA04020A0;
    box->height = 144.0f;
    box->x = 328.0f;
    box->y = 160.0f;
    box->unk14 = -1.8f;
    box->unk18 = 5;
    box->colors[1] = 0xE0000020;
    box->colors[0] = 0xE0000020;
    box->unk10 = 0;
    box->colors[3] = 0xA04020A0;
}

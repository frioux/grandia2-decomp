/* Parked: score 7692. Opens the battle command window; register allocation and the member loop differ widely. */
#include "common.h"

typedef struct  {
    s32 state;
    s32 unk4;
    u8 unk8[8];
    void *actor;
    s32 unk14;
    u8 unk18[4];
    s32 unk1C;
    s32 unk20;
    s32 counts[5];
    u32 *sheet;
    s32 sheetCount;
    u32 *icons;
    f32 iconCount;
    u32 *marks;
    s32 markCount;
    u32 sheetItems[2][3];
    u32 iconItems[4][3];
    u32 markItems[12][3];
} MenuHead;
typedef struct  {
    f32 y;
    f32 x;
    u8 unk8[8];
    s32 unk10;
    f32 slope;
    s32 unk18;
    u32 colour1;
    u32 colour2;
    u32 colour3;
    u32 colour4;
} Window;
typedef struct  {
    MenuHead head;
    u8 unk128[0];
    Window left;
    Window right;
    u8 unk180[0x640];
    s32 unk7C0;
    s32 widthB;
    s32 widthA;
} Menu;
typedef struct  {
    s32 index;
    u8 unk4[0x74];
    s32 item;
    u8 unk7C[0x1D8];
} Actor;
extern Menu *btlUnitInfo;
extern s32 D_00170004;
extern s32 btlSelectMenuMemory;
extern s32 D_00170008[];
extern s32 D_0017001C[];
extern s32 btlUnitHeldItem[];
extern u8 btlItemCounts[];
extern Actor btlUnits[];
extern u8 D_001692B0[][0x14];
extern u8 D_00169260[][0x14];
extern u8 D_001692BB[];
extern Menu *BattleAlloc(s32);
extern void ListWindowCount(void);
extern void TextRender(u8 *, s32, s32);
extern s32 TextWidth();

void BtlUnitInfoOpen(s32 mode, void *actor) {
    Menu *menu;
    Window *window;
    u32 image[16];
    u32 *clear;
    s32 i;
    s32 i_n2;
    s16 temp_new;
    menu = BattleAlloc(0x7CC);
    btlUnitInfo = menu;
    menu->head.actor = actor;
    menu->head.state = 0;
    menu->head.unk1C = 0;
    menu->head.unk20 = 0;
    menu->unk7C0 = 0;
    for (i = 0; i < 4; i++) {
        if (btlUnitHeldItem[i] > 0) {
            Actor *member = &btlUnits[i];
            if ((member->item != 0xA3) && ((member->item >= 0x80) || ((*((s32 *) (((u8 *) member) + 0x94))) != 0xA3))) {
                if ((++btlItemCounts[btlUnitHeldItem[i]]) >= 100) {
                    btlItemCounts[btlUnitHeldItem[i]] = 99;
                }
                btlUnitHeldItem[i] = 0;
            }
        }
    }
    if (mode & 0x10) {
        D_00170004 = -1;
    }
    if ((mode & 0xF) == 1) {
        if (btlSelectMenuMemory != 0) {
            btlSelectMenuMemory = 0;
            D_00170004 = -1;
        }
    } else {
        if (btlSelectMenuMemory != 1) {
            btlSelectMenuMemory = 1;
            D_00170004 = -1;
        }
    }
    ListWindowCount();
    temp_new = menu->head.counts[D_00170004];
    if (menu->head.unk4 <= 0) {
        menu->head.state = 0xFF;
    } else {
        if (D_00170004 < 0) {
            D_00170004 = 0;
            for (i = 0; i < 5; i++) {
                D_0017001C[i] = 0;
                D_00170008[i] = 0;
            }
        }
        while (temp_new <= 0) {
            if ((++D_00170004) >= 5) {
                D_00170004 = 0;
            }
        }
        window = &menu->left;
        window->x = 256.0f;
        window->slope = -2.0f;
        window->colour2 = 0xE0000020;
        window->colour3 = 0xA04020A0;
        window->colour1 = 0xE0000020;
        window->colour4 = 0xA04020A0;
        window->y = 80.0f;
        window->unk10 = 0;
        window = &menu->right;
        window->unk18 = 5;
        window->x = 272.0f;
        window->colour3 = 0xA04020A0;
        do {
        }
        while (0);
        window->y = 176.0f;
        window->slope = -1.8f;
        window->unk18 = 5;
        window->unk10 = 0;
        window->colour2 = 0xE0000020;
        window->colour1 = 0xE0000020;
        window->colour4 = 0xA04020A0;
    }
    clear = ((u32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x4000);
    *clear = 0;
    ((void (*)(u32 *, u32 *, s32, s32)) (*((s32 *) 0x100A18)))(image, clear, 0x8902, 0x100);
    menu->head.sheet = menu->head.sheetItems[0];
    menu->head.sheetCount = 2;
    for (i_n2 = 0; i_n2 < 2; i_n2++) {
        ((void (*)(u32 *, u32 *, s32, s32)) (*((s32 *) 0x100A20)))(menu->head.sheetItems[i_n2], image, 0x102 - i_n2, 0x40800000);
    }
    menu->head.iconCount = 4;
    menu->head.icons = menu->head.iconItems[0];
    for (i = 0; i < 4; i++) {
        ((void (*)(u32 *, u32 *, s32, s32)) (*((s32 *) 0x100A20)))(menu->head.iconItems[i], image, 0x106 - i, 0x40800000);
    }
    menu->head.markCount = 12;
    menu->head.marks = menu->head.markItems[0];
    for (i = 0; i < 12; i++) {
        ((void (*)(u32 *, u32 *, s32, s32)) (*((s32 *) 0x100A20)))(menu->head.markItems[i], image, 0x11C - i, 0x40800000);
    }
    ((void (*)(u32 **)) (*((s32 *) 0x10077C)))(&menu->head.sheet);
    ((void (*)(u32 **)) (*((s32 *) 0x10077C)))(&menu->head.icons);
    ((void (*)(u32 **)) (*((s32 *) 0x10077C)))(&menu->head.marks);
    ((void (*)(u32 *)) (*((s32 *) 0x101798)))(clear);
    ((void (*)(u32 **)) (*((s32 *) 0x100A14)))(&menu->head.sheet);
    menu->head.unk14 = 0;
    TextRender((btlSelectMenuMemory == 0) ? (D_001692B0[D_00170004]) : (D_00169260[D_00170004]), 0, 0x14);
    menu->widthA = TextWidth((btlSelectMenuMemory == 0) ? (D_001692B0[D_00170004]) : (D_00169260[D_00170004]), 0xC);
    menu->widthB = (TextWidth(D_001692BB, 9, i) - TextWidth(D_001692BB, 1)) - 3;
}

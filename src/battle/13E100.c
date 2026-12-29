#include "common.h"
#include "btl_panel.h"
#include "slots.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0x90];
    s32 nextState;
    u8 unkE0[0x174];
} Unit;

typedef struct {
    s32 kind;
    s32 page;
    s32 top[5];
    s32 choice[5];
} MenuPlace;

typedef struct {
    u8 data[0x30];
} TexInfo;

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    TexName *names;
    u32 count;
} TexList;

typedef struct {
    s32 n[5];
} PageCounts;

typedef struct {
    s32 state;
    s32 total;
    u8 unk8[8];
    void *actor;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    PageCounts counts;
    TexList nameList;
    TexList iconList;
    TexList markList;
    TexName names[2];
    TexName icons[4];
    TexName marks[12];
    Panel panels[2];
    u8 unk180[0x640];
    s32 unk7C0;
    s32 markWidth;
    s32 titleWidth;
} Menu;

extern Menu *btlUnitInfo;
extern MenuPlace btlSelectMenuMemory;
extern s32 btlUnitHeldItem[];
extern s8 btlItemCounts[];
extern Unit btlUnits[];
extern u8 D_00169260[][20];
extern u8 D_001692B0[][20];
extern u8 D_001692BB[];
extern void *BattleAlloc(s32);
extern void ListWindowCount(void);
extern void TextRender(u8 *, s32, s32);
extern s32 TextWidth(u8 *, s32);

/* Opens the window of the skills or items: `kind` is the list (1 items), 0x10
 * to start at its top. */
void BtlUnitInfoOpen(s32 kind, void *actor) {
    Menu *menu;
    Panel *panel;
    TexInfo info;
    TexName *name;
    u32 *pixels;
    s32 i;
    s32 n;

    btlUnitInfo = BattleAlloc(0x7CC);
    menu = btlUnitInfo;
    menu->actor = actor;
    menu->state = 0;
    menu->unk1C = 0;
    menu->unk20 = 0;
    menu->unk7C0 = 0;
    for (i = 0; i < 4; i++) {
        if (btlUnitHeldItem[i] > 0) {
            if (btlUnits[i].state != 0xA3 && (btlUnits[i].state >= 0x80 || btlUnits[i].nextState != 0xA3)) {
                if (++btlItemCounts[btlUnitHeldItem[i]] >= 100) {
                    btlItemCounts[btlUnitHeldItem[i]] = 99;
                }
                btlUnitHeldItem[i] = 0;
            }
        }
    }
    if (kind & 0x10) {
        btlSelectMenuMemory.page = -1;
    }
    if ((kind & 0xF) == 1) {
        if (btlSelectMenuMemory.kind != 0) {
            btlSelectMenuMemory.kind = 0;
            btlSelectMenuMemory.page = -1;
        }
    } else {
        if (btlSelectMenuMemory.kind != 1) {
            btlSelectMenuMemory.kind = 1;
            btlSelectMenuMemory.page = -1;
        }
    }
    ListWindowCount();
    if (menu->total <= 0) {
        menu->state = 0xFF;
    } else {
        PageCounts *counts = &menu->counts;

        if (btlSelectMenuMemory.page < 0) {
            s32 k;

            btlSelectMenuMemory.page = 0;
            for (k = 0; k < 5; k++) {
                btlSelectMenuMemory.choice[k] = 0;
                btlSelectMenuMemory.top[k] = 0;
            }
        }
        /* matching quirk: a loop round the loop */
        do {
            while (counts->n[btlSelectMenuMemory.page] <= 0) {
                btlSelectMenuMemory.page++;
                if (btlSelectMenuMemory.page >= 5) {
                    btlSelectMenuMemory.page = 0;
                }
            }
        } while (0);
        panel = &menu->panels[0];
        panel->width = 256.0f;
        panel->height = 80.0f;
        panel->z = -2.0f;
        panel->kind = 5;
        panel->alpha = 0.0f;
        panel->top[0].color = panel->top[1].color = 0xE0000020;
        panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
        panel = &menu->panels[1];
        panel->width = 272.0f;
        panel->height = 176.0f;
        panel->z = -1.8f;
        panel->kind = 5;
        panel->alpha = 0.0f;
        panel->top[0].color = panel->top[1].color = 0xE0000020;
        panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    }
    pixels = ((u32 * (*)(s32)) * (s32 *)memAllocSlot)(0x4000);
    *pixels = 0;
    ((void (*)(TexInfo *, u32 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(&info, pixels, 0x8902, 0x100, 0x20);
    name = menu->names;
    menu->nameList.names = name;
    menu->nameList.count = 2;
    for (n = 2; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x100, 0x40800000);
    }
    name = menu->icons;
    menu->iconList.names = name;
    menu->iconList.count = 4;
    for (n = 4; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x102, 0x40800000);
    }
    name = menu->marks;
    menu->markList.names = name;
    menu->markList.count = 12;
    for (n = 12; n > 0; n--, name++) {
        ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, &info, n + 0x110, 0x40800000);
    }
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->nameList);
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->iconList);
    ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&menu->markList);
    ((void (*)(void *)) * (s32 *)memFreeSlot)(pixels);
    ((s32 (*)(TexList *)) * (s32 *)njSetTextureSlot)(&menu->nameList);
    menu->unk14 = 0;
    if (btlSelectMenuMemory.kind == 0) {
        TextRender(D_001692B0[btlSelectMenuMemory.page], 0, 20);
        menu->titleWidth = TextWidth(D_001692B0[btlSelectMenuMemory.page], 12);
    } else {
        TextRender(D_00169260[btlSelectMenuMemory.page], 0, 20);
        menu->titleWidth = TextWidth(D_00169260[btlSelectMenuMemory.page], 12);
    }
    menu->markWidth = TextWidth(D_001692BB, 9) - TextWidth(D_001692BB, 1) - 3;
}

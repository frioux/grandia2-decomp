#include "common.h"

extern char gSaveGameName[];

/* whether either of the two names differs from the game's */
s32 SaveNameDiffers(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = gSaveGameName;
    s32 differs = 0;
    u32 i;

    for (i = 0; i < 0xE; i++) {
        if (data[i] ^ *name) {
            differs = 1;
        }
        if (second[i] ^ *name) {
            differs = 1;
        }
        name++;
    }
    return differs;
}

typedef struct  {
    void *pos;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *unk1C;
} S205BD0;
extern u8 *gMenuSaveList;
extern u8 gMenuTextTexList[];
extern s32 gMenuCardText[];
extern s32 D_00238708;
extern s32 D_00238738;
extern s32 D_0023873C;
extern s32 D_00238740;
extern s32 D_00238744;
extern s32 D_00238748;
extern s32 D_0023874C;
extern s32 D_00238750;
extern s32 D_00238754;
extern s32 D_00238758;
extern s32 D_00238760;
extern s32 SaveTextLinesDraw(s32);
extern void TextDrawSjisProportional(s32, void *, s32, s32);
extern void TextRenderSjisString(S205BD0 *, s32);

void SaveRowTextDraw(s32 id, s32 slot) {
    S205BD0 r;
    s32 page = slot & 0xF;
    u8 *name = gMenuSaveList;
    name += id * 60;
    r.pos = gMenuTextTexList;
    r.unk4 = page;
    r.width = 0x200;
    r.height = 0x18;
    r.unk10 = 0;
    r.unk14 = 0;
    r.unk18 = 0x200;
    switch (id & 0xF000) {
        case 0x1000:
            SaveTextLinesDraw(D_00238738);
            break;
        case 0x2000:
            SaveTextLinesDraw(D_0023873C);
            break;
        case 0x3000:
            TextDrawSjisProportional(D_00238740, gMenuTextTexList, page, 0x200);
            break;
        case 0x4000:
            TextDrawSjisProportional(D_00238744, gMenuTextTexList, page, 0x200);
            break;
        case 0x5000:
            TextDrawSjisProportional(D_00238748, gMenuTextTexList, page, 0x200);
            break;
        case 0x6000:
            SaveTextLinesDraw(D_0023874C);
            TextDrawSjisProportional(D_00238708, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0x7000:
            SaveTextLinesDraw(D_00238750);
            TextDrawSjisProportional(D_00238708, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0x8000:
            SaveTextLinesDraw(D_00238754);
            break;
        case 0x9000:
            TextDrawSjisProportional(D_00238758, gMenuTextTexList, page, 0x200);
            TextDrawSjisProportional(D_00238708, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0xA000:
            SaveTextLinesDraw(D_00238760);
            TextDrawSjisProportional(D_00238708, gMenuTextTexList, 0xB, 0x80);
            break;
        case 0xB000:
            SaveTextLinesDraw(gMenuCardText[14]);
            TextDrawSjisProportional(gMenuCardText[18], gMenuTextTexList, 0xB, 0x80);
            break;
        default:
            r.width = 0x1B0;
            r.unk1C = name + 0xC;
            TextRenderSjisString(&r, 0x20);
            break;
    }
}

typedef struct  {
    u8 *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} S205E10Window;
extern s32 D_002386FC;
extern s32 gMenuCardSaveEmpty;
extern s32 D_00238718;
extern s32 D_00238700;
extern s32 D_00238704;
extern s32 D_00238710;

void SaveMessageDraw(s32 kind) {
    S205E10Window window;
    window.data = gMenuTextTexList;
    window.unkC = 0x18;
    window.unk4 = 0;
    window.unk8 = 0x200;
    window.unk10 = 0;
    window.unk18 = 0x200;
    window.unk14 = 0;
    switch (kind) {
        case 0:
            SaveTextLinesDraw(D_002386FC);
            break;
        case 1:
            if (gMenuCardSaveEmpty != 0) {
            SaveTextLinesDraw(D_00238718);
        } else {
            SaveTextLinesDraw(D_00238700);
        }
            break;
        case 2:
            SaveTextLinesDraw(D_00238704);
            break;
        case 3:
            SaveTextLinesDraw(D_00238710);
            break;
        case 4:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[24], gMenuTextTexList, 0, 0x200);
            break;
        case 5:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[25], gMenuTextTexList, 0, 0x200);
            break;
        case 6:
            SaveTextLinesDraw(gMenuCardText[27]);
            TextDrawSjisProportional(gMenuCardText[26], gMenuTextTexList, 0, 0x200);
            break;
    }
}

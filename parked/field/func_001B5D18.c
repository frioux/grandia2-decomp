/* Score 1320: the list of saved games, with each one's place, time and
 * party. Same size; hoisted addresses and registers differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow window[4];
} Windows;

typedef struct {
    s32 id[8];
} Table;

typedef struct {
    u32 state;
    u8 pad4[4];
    u32 time;
    u8 padC[0x20];
    u8 members;
    s8 level[8];
    u8 hidden;
    u8 pad36[6];
} Save;

typedef struct {
    s32 time;
} Party;

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13[0x59];
} Member;

extern Windows D_00240B50;
extern Table D_00240BC0;
extern s32 gMenuState[];
extern s32 D_00237298;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuFrame;
extern Party *gSaveData;
extern Member *gMembers;
extern Save *D_0023A390;
extern s32 D_0024683C;
extern u16 gMenuPage;
extern NJS_TEXANIM D_00237EA8[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241DF0[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXLIST gMenuHeadingTexList;
extern s32 func_001BEDE0(void);
extern void func_001A14E8(s32 x, s32 y);
extern void MenuSortByRank(s32 count, s32 *list);
extern void func_001B4E10(s32 time, f32 x, f32 y);
extern void func_001B4FD0(NJS_POINT2 pos, s32 unused, s32 icon, s32 value);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void func_001B5D18(void) {
    NJS_SPRITE sprite;
    Windows windows = D_00240B50;
    s32 list[8];
    NJS_POINT2 pos;
    Table table;
    s32 member;
    Party *party;
    Save *save;
    s32 time;
    s32 count;
    s32 i;
    s32 j;
    s32 who;
    s32 level;
    party = gSaveData;
    table = D_00240BC0;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_00237EA8;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    member = gMenuState[0xC0 / 4];
    if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
        save = &D_0023A390[member];
        time = save->time / 30;
        gMenuMemberCount = 0;
        for (i = 0; i < 8; i++) {
            if (((save->members >> (7 - i)) & 1) && (!((save->hidden >> (7 - i)) & 1))) {
                gMenuMembers[gMenuMemberCount++] = i;
            }
        }
    } else {
        time = (party->time / 30) + func_001BEDE0();
    }
    sprite.tlist = &gMenuHeadingTexList;
    sprite.tanim = D_00237EA8;
    sprite.p.x = (windows.window[0].x + 24.0f) + 12.0f;
    sprite.p.y = windows.window[0].y + 216.0f;
    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
    if (gMenuMemberCount != 0) {
        func_001B4E10(time, (windows.window[0].x + 456.0f) + 12.0f, windows.window[0].y + 216.0f);
    }
    for (i = 0; i < gMenuMemberCount; i++) {
        if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
            who = gMenuMembers[i];
            level = D_0023A390[member].level[who];
        } else {
            who = gMenuMembers[i];
            level = gMembers[who].level;
        }
        do {
        }
        while (0);
        pos.x = (windows.window[0].x + 48.0f) + (i * 132.0f);
        pos.y = windows.window[0].y + 240.0f;
        func_001B4FD0(pos, i, who, level);
    }
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = D_00237EA8;
    D_00237EA8[8].texid = 0;
    if (D_00237298 != 0) {
        if (D_00237298 < 3) {
            func_001A14E8(windows.window[0].x + 72.0f, (windows.window[0].y + 48.0f) + 12.0f);
        }
    } else
        if ((((D_0023A390->state == 1) || (D_0023A390->state == 2)) || (D_0023A390->state == 4)) || (D_0023A390->state == 3)) {
        if (D_00237298 < 3) {
            func_001A14E8(windows.window[0].x + 72.0f, (windows.window[0].y + 48.0f) + 12.0f);
        }
        func_001BBCC8(D_002410E0, 32, windows.window[0].x + 480.0f, (windows.window[0].y + 312.0f) - 4.0f);
        func_001BBC70(D_00237EA8, 12, windows.window[0].x + 432.0f, (windows.window[0].y + 312.0f) - 4.0f);
    } else {
        if ((D_0023A390->state == 0xFFFFFF01) || (D_0023A390->state == 0xFFFFFF03)) {
            func_001A14E8(windows.window[0].x + 72.0f, (windows.window[0].y + 48.0f) + 12.0f);
        } else {
            for (i = 0; i < 6; i++) {
                sprite.tlist = &gMenuTexList;
                sprite.tanim = D_002410E0;
                sprite.p.x = windows.window[0].x;
                if (gMenuPage & 1) {
                    sprite.p.y = (windows.window[0].y + 48.0f) + (i * 72);
                } else {
                    do {
                        sprite.p.y = (windows.window[0].y + 48.0f) + (i * 24);
                    }
                    while (0);
                }
                func_001BE7E0((D_0024683C + i) + 1, &sprite, -16.0f, 1, 2);
                func_001BBCC8(D_002410E0, 19, sprite.p.x, sprite.p.y);
                func_001BBC70(D_00237EA8, 8, sprite.p.x + 12.0f, sprite.p.y);
                save = &D_0023A390[D_0024683C + i];
                do {
                    if (save->state == 0) {
                        time = save->time / 30;
                        if (gMenuPage & 1) {
                            do {
                                sprite.p.y = (windows.window[0].y + 48.0f) + (i * 72);
                            }
                            while (0);
                        } else {
                            sprite.p.y = (windows.window[0].y + 48.0f) + (i * 24);
                        }
                        func_001B4E10(time, (windows.window[0].x + 456.0f) + 12.0f, sprite.p.y);
                    }
                }
                while (0);
                if (gMenuPage & 1) {
                    save = &D_0023A390[D_0024683C + i];
                    do {
                    }
                    while (0);
                    count = 0;
                    for (j = 0; j < 8; j++) {
                        if (((save->members >> (7 - j)) & 1) && (!((save->hidden >> (7 - j)) & 1))) {
                            list[count++] = j;
                        }
                    }
                    MenuSortByRank(count, list);
                    for (j = 0; j < count; j++) {
                        who = list[j];
                        pos.x = (windows.window[0].x + 48.0f) + (j * 132.0f);
                        pos.y = sprite.p.y + 24.0f;
                        func_001B4FD0(pos, j, who, D_0023A390[D_0024683C + i].level[who]);
                    }
                    if (i > 0) {
                        break;
                    }
                }
                D_00237EA8[8].texid++;
            }
            if (gMenuPage & 1) {
                func_001BBEA8(0x240, 0x48, windows.window[0].x, (windows.window[0].y + 48.0f) + ((member - D_0024683C) * 72));
            } else {
                func_001BBEA8(0x240, 0x18, windows.window[0].x, (windows.window[0].y + 48.0f) + ((member - D_0024683C) * 24));
            }
        }
        func_001BBCC8(D_00241DF0, 0, (windows.window[0].x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), windows.window[0].y);
        func_001BBCC8(D_00241DF0, 1, ((windows.window[0].x + windows.window[0].width) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), windows.window[0].y);
    }
}

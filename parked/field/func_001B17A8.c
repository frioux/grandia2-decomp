/* Score 8055: the egg and magic screen. Real code; 28 bytes short and
 * register allocation differs through much of it. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow window[7];
} Windows;

typedef struct {
    MovingWindow members;
    MovingWindow skills;
    MovingWindow list;
} Screen;

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13[0x59];
} Member;

typedef struct {
    u8 pad0[0x1A];
    u8 block;
    u8 pad1B[0x29];
    s32 tree;
    u8 pad48[8];
} Item;

typedef struct {
    s8 spell;
    s8 level;
    s16 need;
} Teach;

typedef struct {
    u8 pad0[0x17];
    s8 text;
    u8 pad18[0x54];
} Spell;

typedef struct {
    s8 id;
    u8 pad1;
    u16 level;
} Cast;

typedef struct {
    u16 mark;
    u16 pad;
} Mark;
typedef union  {
    struct  {
        f32 x;
        f32 y;
        u16 name;
        s16 mode;
        u16 mark;
    } p;
    u8 pad[0x80];
} Place;

typedef struct {
    s32 column[3];
} Columns;

extern Windows D_002406D0;
extern Columns D_002406C0;
extern s32 gMenuState[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u32 D_002373E4;
extern s32 gMenuFrame;
extern Member *gMembers;
extern Item *mapModelTable;
extern Teach (*D_0023A374)[18];
extern Spell *D_0023A37C;
extern Cast (*D_0023A380)[6];
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern s32 D_002468C0[];
extern s32 D_002468E0[];
extern s32 D_00246900;
extern s32 D_00246908[];
extern Mark D_00246930[][8];
extern s32 D_00246A70;
extern NJS_TEXANIM D_00237D18[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241D60[];
extern NJS_TEXANIM D_00241DF0[];
extern NJS_TEXLIST gMenuTexList;
extern s32 EvtScnrFlagGet(s32 flag);
extern void MenuDrawItemHelp(s32 item, s32 value);
extern void func_001A4E50(s32 item, s32 index);
extern void MenuDrawSkillName(s8 id, u16 level);
extern void MenuDrawSetSkillName(s32 item, s32 index);
extern void func_001B8C08(void);
extern void func_001B9518(Place *place, s32 state, s32 who, s32 level);
extern void func_001B97F0(s32 member, f32 x, f32 y);
extern void func_001B9CB8(Member *member, f32 x, f32 y);
extern void func_001BA118(s32 item, s32 count, f32 x, f32 y);
extern void func_001BA398(s32 item, s32 count, f32 x, f32 y);
extern void func_001BA488(Place *place, s32 member, s32 slot);
extern void func_001BA9B8(Place *place, s32 id, s32 level);
extern void func_001BAE50(Place *place, s32 egg, s32 index, s32 member);
extern void func_001BBBC8(s32 n, f32 x, f32 y);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);
extern void func_001BBF78(s32 width, s32 height, f32 x, f32 y);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern s32 func_001C9B80(s32 item);
extern s32 func_001C9D00(s32 item);

void func_001B17A8(void) {
    NJS_SPRITE sprite;
    Windows windows = D_002406D0;
    Place place;
    Columns columns;
    Spell *spells;
    s32 caster;
    s32 row;
    s32 entry;
    s32 slot;
    s32 egg;
    s32 spell;
    Teach (*teach)[18];
    s32 state;
    s32 page;
    s32 id;
    Screen *screen;
    Item *items;
    Member *member;
    s32 i;
    s32 j;
    spell = gMenuState[0x74 / 4];
    caster = gMenuState[0x60 / 4];
    row = gMenuState[0x64 / 4];
    entry = gMenuState[0x68 / 4];
    slot = gMenuState[0x6C / 4];
    egg = gMenuState[0x70 / 4];
    state = gMenuMemberStates[caster];
    spells = D_0023A37C;
    teach = D_0023A374;
    items = mapModelTable;
    columns = D_002406C0;
    screen = gMovingWindows;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_00237D18;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    page = spell / 6;
    id = gMenuMembers[caster];
    if (!(gMenuPage & 0xF0)) {
        func_001BBCC8(D_00241DF0, 0, (((columns.column[(gMenuPage & 0xF00) >> 8] * 48) + 328.0f) - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), 48.0f);
        func_001BBCC8(D_00241DF0, 1, (((columns.column[(gMenuPage & 0xF00) >> 8] * 48) + 328.0f) + 24.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), 48.0f);
    }
    switch (gMenuPage) {
        case 0x4000:
            func_001BBC70(D_00237D18, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
            if (EvtScnrFlagGet(0x8DF) != 0) {
            member = gMembers;
            member += gMenuMembers[0];
            place.p.x = (windows.window[0].x + 24.0f) + 0.0f;
            place.p.y = windows.window[0].y + 48.0f;
            place.p.mode = -1;
            func_001B9518(&place, 0, caster, member->level);
        } else {
            for (i = 0; i < gMenuMemberCount; i++) {
                id = gMenuMembers[i];
                member = &gMembers[id];
                place.p.x = (windows.window[0].x + 24.0f) + (i * 120);
                place.p.y = windows.window[0].y + 48.0f;
                place.p.mode = -1;
                func_001B9518(&place, id, i, member->level);
            }
        }
            func_001BBF78(100, 100, ((windows.window[0].x + 24.0f) + (caster * 120)) - 4.0f, (windows.window[0].y + 48.0f) - 4.0f);
            break;
        case 0x4010:
            member = gMembers;
            member += id;
            func_001BBC70(D_00237D18, 0xB, screen->skills.window.x + 24.0f, screen->skills.window.y + 1.0f);
            place.p.mode = 0;
            do {
        }
        while (0);
            place.p.x = screen->members.window.x;
            place.p.y = screen->members.window.y;
            if (EvtScnrFlagGet(0x8DF) != 0) {
            func_001B9518(&place, gMenuMembers[0], caster, member->level);
        } else
            if (D_002373E4 & 2) {
            func_001B9518(&place, state, caster + 4, member->level);
        } else {
            func_001B9518(&place, state, caster, member->level);
        }
            func_001B97F0(id, screen->members.window.x + 120.0f, windows.window[2].y);
            func_001B9CB8(member, screen->members.window.x + 120.0f, windows.window[2].y + 72.0f);
            place.p.x = screen->skills.window.x;
            place.p.name = 4;
            place.p.y = screen->skills.window.y + 48.0f;
            for (i = 0; i < 6; i++) {
            func_001BA488(&place, id, i);
            place.p.y += 40.0f;
            place.p.name++;
        }
            func_001BBEA8(screen->skills.window.width, 0x28, screen->skills.window.x, (screen->skills.window.y + 48.0f) + (row * 40.0f));
            if (gMenuMemberCount > 1) {
            func_001BBCC8(D_00241DF0, 0, (screen->members.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->members.window.y - 56.0f);
            func_001BBCC8(D_00241DF0, 1, (screen->members.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->members.window.y - 56.0f);
        }
            func_001B8C08();
            if (D_002373E4 & 0x40) {
            D_002373E4 &= ~0x40;
            {
                Cast *cast = D_0023A380[id + 1];
                MenuDrawSkillName(cast[row].id, cast[row].level);
            }
        } else
            if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & (~0x80)) | 0x40;
        }
            break;
        case 0x4100:
            do {
            func_001BBC70(D_00237D18, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
        }
        while (0);
            if (D_00246A70 != 0) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    if (D_00246908[(i * 2) + j] != 0) {
                        func_001BA118(D_00246908[(i * 2) + j], ((i * 2) + 4) + j, (windows.window[0].x + 24.0f) + (j * 240.0f), ((windows.window[0].y + 48.0f) + (i * 24.0f)) - 4.0f);
                    }
                }
            }
            func_001BBEA8(0xE0, 0x18, (windows.window[0].x + 24.0f) + ((entry & 1) * 240.0f), ((windows.window[0].y + 48.0f) + ((entry / 2) * 24.0f)) - 4.0f);
        }
            break;
        case 0x4110:
            func_001BBC70(D_00237D18, 0xB, screen->skills.window.x + 24.0f, screen->skills.window.y + 1.0f);
            func_001BA118(D_00246908[entry], 2, screen->list.window.x + 24.0f, screen->list.window.y);
            func_001BBC70(D_00237D18, 9, screen->list.window.x + 24.0f, screen->list.window.y + 24.0f);
            sprite.tlist = &gMenuTexList;
            sprite.tanim = D_002410E0;
            sprite.p.x = screen->list.window.x + 168.0f;
            sprite.p.y = screen->list.window.y + 24.0f;
            func_001BE7E0(func_001C9D00(D_00246908[entry]), &sprite, -16.0f, 1, 2);
            func_001BBC70(D_00237D18, 7, screen->list.window.x + 12.0f, (screen->list.window.y + 72.0f) - 2.0f);
            func_001BBC70(D_00237D18, 8, screen->list.window.x + 12.0f, (screen->list.window.y + 96.0f) - 2.0f);
            place.p.x = screen->skills.window.x;
            place.p.name = 4;
            place.p.mode = 2;
            place.p.y = (screen->skills.window.y + 48.0f) - 4.0f;
            for (i = 0; i < 6; i++) {
            place.p.mark = D_00246930[entry][i].mark;
            func_001BA9B8(&place, D_00246908[entry], i);
            place.p.y += 40.0f;
            place.p.name++;
        }
            func_001BBEA8(screen->skills.window.width, 0x28, screen->skills.window.x, ((screen->skills.window.y + 48.0f) + ((slot % 6) * 40.0f)) - 4.0f);
            if (D_00246A70 > 1) {
            func_001BBCC8(D_00241DF0, 0, (screen->list.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y);
            func_001BBCC8(D_00241DF0, 1, ((screen->list.window.x + 264.0f) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y);
        }
            func_001BBBC8(0x10, 40.0f, 408.0f);
            func_001B8C08();
            if (D_002373E4 & 0x40) {
            D_002373E4 &= ~0x40;
            MenuDrawItemHelp(D_00246908[entry], 0xE);
            MenuDrawSetSkillName(D_00246908[entry], slot);
        } else
            if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & (~0x80)) | 0x40;
        }
            break;
        case 0x4200:
            func_001BBC70(D_00237D18, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
            if (D_00246900 != 0) {
            sprite.tlist = &gMenuTexList;
            for (i = 0; i < 4; i++) {
                for (j = 0; (j < 2) && (((i * 2) + j) < D_00246900); j++) {
                    func_001BA398(D_002468C0[(i * 2) + j], ((i * 2) + 4) + j, (windows.window[0].x + 24.0f) + (j * 240), ((windows.window[0].y + 48.0f) + (i * 24)) - 4.0f);
                }
            }
            func_001BBEA8(0xE0, 0x18, (windows.window[0].x + 24.0f) + ((egg & 1) * 240.0f), ((windows.window[0].y + 48.0f) + ((egg / 2) * 24.0f)) - 4.0f);
        }
            break;
        case 0x4210: {
            Item *item = &items[D_002468C0[egg]];
            do {
                do {
                    if (item->tree != (-1)) {
                        Teach *list = teach[(((u8 *) items) + item->tree)[0x1A]];
                        Spell *taught = &spells[list[spell].spell];
                        s32 total = 0;
                        for (i = 0; i < 18; i++) {
                            total += list[i].level;
                        }
                        if (total >= list[spell].need) {
                            func_001BBBC8(taught->text, 40.0f, 408.0f);
                        }
                    }
                }
                while (0);
            }
            while (0);
        }
            D_00237D18[11].texid = 0xF;
            for (i = 0; i < 3; i++) {
            func_001BBC70(D_00237D18, 0xB, (screen->skills.window.x + 12.0f) + (i * 96.0f), screen->skills.window.y + 1.0f);
            D_00237D18[11].texid++;
        }
            D_00237D18[11].texid = 0xF;
            func_001BBEA8(0x48, 0x18, (screen->skills.window.x + 12.0f) + ((spell / 6) * 96), screen->skills.window.y + 1.0f);
            func_001BA398(D_002468C0[egg], 2, screen->list.window.x + 24.0f, screen->list.window.y);
            do {
        }
        while (0);
            func_001BBC70(D_00237D18, 9, screen->list.window.x + 24.0f, screen->list.window.y + 24.0f);
            sprite.tlist = &gMenuTexList;
            sprite.tanim = D_002410E0;
            sprite.p.x = screen->list.window.x + 168.0f;
            sprite.p.y = screen->list.window.y + 24.0f;
            func_001BE7E0(func_001C9B80(D_002468C0[egg]), &sprite, -16.0f, 1, 2);
        {
            s32 element = D_002468E0[egg];
            if (element != (-1)) {
                do {
                }
                while (0);
                if (element >= 7) {
                    func_001BBCC8(D_00241D60, 0, screen->list.window.x + 216.0f, screen->list.window.y + 24.0f);
                } else
                    if (element == 6) {
                    func_001BBCC8(D_00241D60, 3, screen->list.window.x + 216.0f, screen->list.window.y + 24.0f);
                } else {
                    func_001BBCC8(D_00241D60, element, screen->list.window.x + 216.0f, screen->list.window.y + 24.0f);
                }
            }
        }
            func_001BBC70(D_00237D18, 7, screen->list.window.x + 12.0f, (screen->list.window.y + 72.0f) - 2.0f);
            func_001BBC70(D_00237D18, 8, screen->list.window.x + 12.0f, (screen->list.window.y + 96.0f) - 2.0f);
            if (D_00246900 > 1) {
            func_001BBCC8(D_00241DF0, 0, (screen->list.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y);
            func_001BBCC8(D_00241DF0, 1, ((screen->list.window.x + 264.0f) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y);
        }
            place.p.x = screen->skills.window.x;
            place.p.y = (screen->skills.window.y + 48.0f) - 4.0f;
            place.p.name = 4;
            for (i = 0; i < 6; i++) {
            if ((i + (page * 6)) < 18) {
                func_001BAE50(&place, D_002468C0[egg], i + (page * 6), id);
                place.p.y += 40.0f;
                place.p.name++;
            }
        }
            func_001BBEA8(screen->skills.window.width, 0x28, screen->skills.window.x, ((screen->skills.window.y + 48.0f) + ((spell % 6) * 40.0f)) - 4.0f);
            sprite.tanim = D_00241DF0;
            if (spell >= 6) {
            sprite.p.x = (screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
            sprite.p.y = screen->skills.window.y + 144.0f;
            DrawSprite2D(&sprite, 4, -14.9f, 0x22);
        }
            if ((((spell / 6) * 6) + 6) < 18) {
            sprite.p.x = (screen->skills.window.x + 264.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
            sprite.p.y = screen->skills.window.y + 144.0f;
            DrawSprite2D(&sprite, 5, -14.9f, 0x22);
        }
            func_001B8C08();
            if (D_002373E4 & 0x40) {
            D_002373E4 &= ~0x40;
            MenuDrawItemHelp(D_002468C0[egg], 0xE);
            func_001A4E50(D_002468C0[egg], spell);
        } else
            if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & (~0x80)) | 0x40;
        }
            break;
    }
}

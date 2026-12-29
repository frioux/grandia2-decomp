#include "common.h"
#include "field_draw.h"

/* the skill screen: the member's skills, the skill books and what each skill
 * costs */

typedef struct {
    MenuWindow window[9];
} Windows;

typedef struct {
    MovingWindow members;
    MovingWindow skills;
    MovingWindow list;
} Screen;

typedef struct {
    u8 pad0[0x4C];
    s8 count;
    s8 equipped[6];
    s8 slot[0x19];
} Member;

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
    s16 mark;
} SkillPlace;

typedef struct {
    u16 mark;
    u16 pad;
} Mark;

extern Windows D_00240798;
extern s32 gMenuState[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u32 D_002373E4;
extern volatile s32 gMenuFrame;
extern s32 D_002388E4;
extern Member *gMembers;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern s32 D_00246908[];
extern Mark D_00246930[][8];
extern s32 D_00246A70;
extern NJS_TEXANIM D_00237E08[];
extern NJS_TEXANIM D_00237FC0[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241D60[];
extern NJS_TEXANIM D_00241DF0[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXLIST gMenuHeadingTexList;
extern void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
extern void MenuDrawSetSkillName(s32 member, s32 index);
extern void MenuDrawMemberSets(s32 member, s32 row, s32 count);
extern void func_001B8C08(void);
extern void func_001BA118(s32 item, s32 count, f32 x, f32 y);
extern void func_001BA838(SkillPlace *place, s32 member, s32 slot);
extern void func_001BA9B8(SkillPlace *place, s32 id, s32 level);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void func_001B3528(void) {
    NJS_SPRITE sprite;
    Windows windows = D_00240798;
    SkillPlace place;
    s32 who;
    s32 slot;
    s32 entry;
    s32 level;
    s32 page;
    s32 id;
    s32 state;
    Member *m = gMembers;
    Screen *screen;
    s32 i;
    who = gMenuState[0x78 / 4];
    screen = gMovingWindows;
    slot = gMenuState[0x7C / 4];
    entry = gMenuState[0x80 / 4];
    level = gMenuState[0x84 / 4];
    page = gMenuState[0x88 / 4];
    id = gMenuMembers[who];
    m += id;
    state = gMenuMemberStates[who];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_00237E08;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    switch (gMenuPage) {
        case 0x5000:
            func_001BBD20(5, windows.window[0].x, windows.window[0].y - 56.0f);
            func_001BBC70(D_00237E08, 1, windows.window[0].x + 32.0f, (windows.window[0].y - 48.0f) - 4.0f);
            func_001BBC70(D_00237E08, 3, windows.window[0].x + 24.0f, windows.window[0].y);
            if (id >= 7) {
            func_001BBCC8(D_00241D60, 0, screen->members.window.x, screen->members.window.y - 48.0f);
            func_001BBCC8(D_00237FC0, 0, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
        } else {
            func_001BBCC8(D_00241D60, state, screen->members.window.x, screen->members.window.y - 48.0f);
            func_001BBCC8(D_00237FC0, state, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
        }
            if (!(D_002373E4 & 0x30)) {
            if (screen->members.frames < 6) {
                place.name = 4;
                place.x = screen->members.window.x + 24.0f;
                place.y = screen->members.window.y;
                for (i = 0; i < m->count; i++) {
                    func_001BA838(&place, id, i);
                    place.y += 24.0f;
                    place.name++;
                }
            }
        } else
            if (D_002373E4 & 0x20) {
            D_002373E4 = (D_002373E4 & (~0x20)) | 0x10;
        } else
            if (D_002373E4 & 0x10) {
            MenuDrawMemberSets(id, 4, m->count);
            D_002373E4 &= ~0x10;
        }
{ s32 t = gMenuFrame; func_001BBCC8(D_00241DF0, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((t % 24) - 12.0f)); }
            break;
        case 0x5100:
        case 0x5200:
            sprite.tlist = &gMenuTexList;
            if (gMenuPage == 0x5100) {
            sprite.tanim = D_00241DF0;
            if (gMenuMemberCount > 1) {
                sprite.p.x = (screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->skills.window.y - 56.0f;
                DrawSprite2D(&sprite, 0, -15.0f, 0x22);
                sprite.p.x = (screen->skills.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->skills.window.y - 56.0f;
                DrawSprite2D(&sprite, 1, -15.0f, 0x22);
            }
        }
            sprite.tanim = D_00237E08;
            if (gMenuPage == 0x5100) {
            sprite.tlist = &gMenuTextTexList;
            sprite.p.x = screen->list.window.x + 48.0f;
            sprite.p.y = screen->list.window.y;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            func_001BBEA8(0x48, 0x18, (screen->list.window.x + 48.0f) + (page * 84.0f), screen->list.window.y);
            if (!(D_002373E4 & 0x30)) {
                sprite.tanim = D_00237E08;
                place.x = screen->list.window.x;
                place.name = 4;
                place.y = screen->list.window.y + 48.0f;
                place.mark = 0xFF;
                place.mode = 0;
                for (i = 0; i < m->count; i++) {
                    func_001BA9B8(&place, m->equipped[i], m->slot[i]);
                    place.y += 40.0f;
                    place.name++;
                }
            } else
                if (D_002373E4 & 0x20) {
                D_002373E4 = (D_002373E4 & (~0x20)) | 0x10;
            } else
                if (D_002373E4 & 0x10) {
                MenuDrawMemberSets(id, 4, m->count);
                D_002373E4 &= ~0x10;
            }
            func_001BBEA8(0x108, 0x28, screen->list.window.x, (screen->list.window.y + 48.0f) + (slot * 40.0f));
        } else {
            sprite.tlist = &gMenuTexList;
            sprite.tanim = D_002410E0;
            sprite.p.x = screen->list.window.x + 216.0f;
            sprite.p.y = screen->list.window.y;
            func_001BE7E0(entry + 1, &sprite, -16.0f, 1, 2);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            func_001BE7E0(D_00246A70, &sprite, -16.0f, 1, 2);
            func_001BA118(D_00246908[entry], 3, screen->list.window.x, screen->list.window.y);
            place.name = 4;
            place.x = screen->list.window.x;
            place.mode = 1;
            place.y = screen->list.window.y + 48.0f;
            for (i = 0; i < 6; i++) {
                place.mark = D_00246930[entry][i].mark;
                func_001BA9B8(&place, D_00246908[entry], i);
                place.y += 40.0f;
                place.name++;
            }
            func_001BBEA8(0x108, 0x28, screen->list.window.x, (screen->list.window.y + 48.0f) + (level * 40.0f));
            if (m->equipped[slot] != 0) {
                place.name = 2;
                place.x = windows.window[4].x;
                place.y = windows.window[4].y + 216.0f;
                place.mark = 0xFF;
                place.mode = 0;
                func_001BA9B8(&place, m->equipped[slot], m->slot[slot]);
            }
            if (D_00246A70 > 1) {
                sprite.tanim = D_00241DF0;
                sprite.tlist = &gMenuTexList;
                sprite.p.x = (screen->list.window.x - 12.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->list.window.y + (screen->list.window.height / 2);
                DrawSprite2D(&sprite, 4, -15.0f, 0x22);
                sprite.p.x = ((screen->list.window.x + screen->list.window.width) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->list.window.y + (screen->list.window.height / 2);
                DrawSprite2D(&sprite, 5, -15.0f, 0x22);
            }
        }
            func_001B8C08();
            if (D_002373E4 & 0x40) {
            D_002373E4 &= ~0x40;
            if (gMenuPage == 0x5100) {
                if (m->equipped[slot] != 0) {
                    MenuDrawSetSkillName(m->equipped[slot], m->slot[slot]);
                } else {
                    TextDrawSjisProportional(D_002388E4, &gMenuHeadingTexList, 0, 0x200);
                }
            } else
                if (gMenuPage == 0x5200) {
                MenuDrawSetSkillName(D_00246908[entry], level);
            }
        } else
            if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & (~0x80)) | 0x40;
        }
            break;
    }
}

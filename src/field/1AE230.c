#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    MenuWindow windows[7];
} Layout;

typedef struct {
    s8 entry;
    s8 rank;
    s16 limit;
} Skill;

typedef struct {
    Skill skill[18];
} Set;

typedef struct {
    u8 pad0[0x1A];
    u8 set;
} Link;

typedef struct {
    u8 pad0[0x44];
    u32 link;
    u8 pad48[8];
} Item;

typedef struct {
    s8 entry;
    s8 rank;
    u16 value;
} Slot;

typedef struct {
    Slot slot[6];
} Row;

typedef struct {
    u8 pad0[0x4A];
    s16 item;
    u8 pad4C[0x20];
} Member;

typedef struct {
    u8 pad0[0x17];
    s8 name;
    u8 pad18[0x54];
} Entry;

extern const Layout gMenuSkillWindowPlaces;
extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern MovingWindow *gMovingWindows;
extern u16 gMenuPage;
extern Member *gMembers;
extern Item *gItemTable;
extern Set *gSkillBookTable;
extern Entry *gSkillTable;
extern Row *gMemberSkillTable;

#define sysMemcpy (*(void *(**)(void *, void *, s32))memcpySlot)

void MenuDrawHelpWindow(void);
void MenuDrawWindow(MenuWindow *window, s32 style);
void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

void MenuSkillDrawWindows(void) {
    Layout layout = gMenuSkillWindowPlaces;
    MovingWindow moving;
    MovingWindow *panels = gMovingWindows;
    s32 index = gMenuState[0x1C / 4];
    Member *member = gMembers;
    s32 id = gMenuMembers[gMenuState[0x18 / 4]];

    member += id;
    if (gMenuPage != 0x1100) {
        MenuDrawHelpWindow();
    }
    switch (gMenuPage) {
    case 0x1000:
        MenuDrawWindow(&layout.windows[0], 0);
        break;
    case 0x1100:
        sysMemcpy(&moving, &panels[2], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 40.0f;
        MenuMovingWindowDrawDivider(&moving, 0);
        break;
    case 0x1110:
        MenuDrawWindow(&layout.windows[6], 0);
    case 0x1120:
        MenuDrawWindow(&layout.windows[4], 0);
        break;
    }
    if (gMenuPage != 0x1000) {
        Item *item = gItemTable;
        Set *set = gSkillBookTable;
        Entry *entry = gSkillTable;
        Row *row = gMemberSkillTable;
        u8 *base = (u8 *) item;

        if (member->item != 0 && index >= 6) {
            item += member->item;
            if (item->link != 0xFFFFFFFF) {
                s32 total = 0;
                s32 i;

                set += ((Link *) (base + item->link))->set;
                entry += set->skill[index - 6].entry;
                for (i = 0; i < 18; i++) {
                    total += set->skill[i].rank;
                }
                if (total >= set->skill[index - 6].limit) {
                    MenuDrawSkillKindIcon(entry->name, 40.0f, 408.0f);
                }
            }
        } else if (index < 6) {
            row += id + 1;
            entry += row->slot[index].entry;
            if (ScriptVarCompare(1, 8, row->slot[index].value, 3) != 0) {
                MenuDrawSkillKindIcon(entry->name, 40.0f, 408.0f);
            }
        }
    }
}

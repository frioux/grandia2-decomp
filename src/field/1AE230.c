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

extern const Layout D_00240238;
extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern MovingWindow *D_0023848C;
extern u16 D_002397EC;
extern Member *D_0023A360;
extern Item *mapModelTable;
extern Set *D_0023A374;
extern Entry *D_0023A37C;
extern Row *D_0023A380;

#define sysMemcpy (*(void *(**)(void *, void *, s32))memcpySlot)

void func_001B9070(void);
void func_001BF0A0(MenuWindow *window, s32 style);
void func_001BFD38(MovingWindow *window, s32 style);
void func_001BBBC8(s32 n, f32 x, f32 y);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

void func_001AE230(void) {
    Layout layout = D_00240238;
    MovingWindow moving;
    MovingWindow *panels = D_0023848C;
    s32 index = D_002372C0[0x1C / 4];
    Member *member = D_0023A360;
    s32 id = D_002373A0[D_002372C0[0x18 / 4]];

    member += id;
    if (D_002397EC != 0x1100) {
        func_001B9070();
    }
    switch (D_002397EC) {
    case 0x1000:
        func_001BF0A0(&layout.windows[0], 0);
        break;
    case 0x1100:
        sysMemcpy(&moving, &panels[2], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 40.0f;
        func_001BFD38(&moving, 0);
        break;
    case 0x1110:
        func_001BF0A0(&layout.windows[6], 0);
    case 0x1120:
        func_001BF0A0(&layout.windows[4], 0);
        break;
    }
    if (D_002397EC != 0x1000) {
        Item *item = mapModelTable;
        Set *set = D_0023A374;
        Entry *entry = D_0023A37C;
        Row *row = D_0023A380;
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
                    func_001BBBC8(entry->name, 40.0f, 408.0f);
                }
            }
        } else if (index < 6) {
            row += id + 1;
            entry += row->slot[index].entry;
            if (ScriptVarCompare(1, 8, row->slot[index].value, 3) != 0) {
                func_001BBBC8(entry->name, 40.0f, 408.0f);
            }
        }
    }
}

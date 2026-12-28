/* PARKED at score 175: close to func_001A5618 (matched), but the disc has no early return
 * when the link is -1. */
#include "common.h"

typedef struct {
    s8 who;
    s8 count;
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
    u8 pad0[0x44];
    u8 name[0x6C - 0x44];
} Entry;

typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} TextRender;

extern Item *D_0023A368;
extern Entry *D_0023A37C;
extern Set *D_0023A374;
extern s32 D_002388E4;
extern s32 D_002388EC;
extern s32 D_002397E0;

void func_0019FE38(TextRender *render, s32 length);
void func_0019FA00(s32 file, void *slot, s32 offset, s32 size);

void func_001A4E50(s32 id, s32 index) {
    Item *item = D_0023A368;
    Set *set = D_0023A374;
    Entry *entry = D_0023A37C;
    u8 *base = (u8 *) item;
    Link *next;
    s32 total;
    s32 i;

    if (id != -1) {
        item += id;
        next = (Link *)(base + item->link);
        if (item->link == 0xFFFFFFFF) {
            return;
        }
        set += next->set;
        total = 0;
        for (i = 0; i < 18; i++) {
            total += set->skill[i].count;
        }
        entry += set->skill[index].who;
    } else if (index != id) {
        entry += index;
    }
    if (id != -1 || index != id) {
        if (id != -1 && total < set->skill[index].limit) {
            func_0019FA00(D_002388EC, &D_002397E0, 0, 0x200);
        } else {
            TextRender r;

            r.texture = &D_002397E0;
            r.page = 0;
            r.width = 0x1E0;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x200;
            r.text = entry->name;
            func_0019FE38(&r, 0x28);
        }
    } else {
        func_0019FA00(D_002388E4, &D_002397E0, 0, 0x200);
    }
}

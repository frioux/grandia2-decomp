/* score 720, 42 rows differ: 252 bytes against the disc's 248. */
#include "common.h"

typedef struct {
    s32 key;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;
extern E D_00BB5C18[500];
extern s32 D_00BB8AF8;
extern char D_003FDB70[], D_003FDB90[];
extern void func_002A6A80(const char *);

E *func_00267BE8(s32 key) {
    E *e = D_00BB5C18;
    E *empty = 0;
    s32 used = 0;
    s32 i;

    for (i = 0; i < 500; i++, e++) {
        if (e->flags & 1) {
            if (e->key == key && !(e->flags & 0x20)) {
                e->flags = (e->flags | 2) & ~4;
                e->age = 0;
                return e;
            }
            used++;
        } else if (empty == 0) {
            empty = e;
        }
        if (used >= D_00BB8AF8 && empty != 0) {
            break;
        }
    }
    if (D_00BB8AF8 >= 500) {
        func_002A6A80(D_003FDB70);
    } else if (empty != 0) {
        empty->flags = 7;
        empty->age = 0;
        empty->unk10 = 0;
        empty->unk4 = 0;
        D_00BB8AF8++;
        empty->key = key;
        empty->unk8 = 0;
        return empty;
    } else {
        func_002A6A80(D_003FDB90);
    }
    return 0;
}


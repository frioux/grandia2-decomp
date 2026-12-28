/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s32 (*func)(void *, s32 *, s32);
    s32 arg;
} Entry;
typedef struct {
    u8 pad[0xC];
    Entry e[1];
} Table;
typedef struct {
    u8 pad[0x40];
    Table *table;
} Obj;
s32 _sceMpegDoCallback(Obj *arg0, s32 *arg1) {
    s32 ret = 0;
    Table *t;
    if (arg0 != ((void *)0)) {
        t = arg0->table;
        if (t != ((void *)0)) {
            if (t->e[*arg1].func != ((void *)0)) {
                ret = t->e[*arg1].func(arg0, arg1, t->e[*arg1].arg);
            }
        }
    }
    return ret;
}

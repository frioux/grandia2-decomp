#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[0x3C];
    u16 refs;
} S233C10Tex;

typedef struct {
    u8 pad0[8];
    S233C10Tex *tex;
} S233C10Entry;

typedef struct {
    S233C10Entry *entries;
    s32 count;
} S233C10;

extern void func_00233BC8(s32);
extern void func_00233CB0(S233C10Tex *);

void func_00233C10(S233C10 *arg0) {
    S233C10Tex *tex;
    s32 n;
    s32 i;

    n = arg0->count;
    for (i = 0; i < n; i++) {
//{
        tex = arg0->entries[i].tex;
//|
        tex = (i + arg0->entries)->tex;
//|
        tex = i[arg0->entries].tex;
//|
        {
            S233C10Entry *base = arg0->entries;
            tex = base[i].tex;
        }
//}
        if (tex->refs >= 2) {
            tex->refs--;
        } else {
            func_00233BC8(tex->id);
            (*(void (**)(S233C10Tex *))0x1008B4)(tex);
            func_00233CB0(tex);
        }
    }
}

#include "common.h"

typedef struct {
    u8 pad0[0x40];
    u16 refs;
} S234278Tex;

typedef struct {
    u8 pad0[8];
    S234278Tex *tex;
} S234278Entry;

typedef struct {
    S234278Entry *entries;
    s32 count;
} S234278;

extern S234278 *func_00209FA8(void);
extern S234278Entry *func_00209F68(s32);
extern S234278Tex *func_00234328(s32);

S234278 *func_00234278(s32 *arg0) {
    s32 n = arg0[0];
    S234278 *set = func_00209FA8();
    S234278Entry *entries = func_00209F68(n);
    S234278Tex *tex;
    s32 i;

    set->count = n;
    set->entries = entries;
//{
    for (i = 0; i < n; i++) {
        tex = func_00234328(arg0[i + 1]);
        entries[i].tex = tex;
        tex->refs++;
    }
//|
    for (i = 0; i < n; i++) {
        entries[i].tex = func_00234328(arg0[i + 1]);
        entries[i].tex->refs++;
    }
//|
    for (i = 0; i < n; i++) {
        entries[i].tex = tex = func_00234328((arg0 + 1)[i]);
        tex->refs++;
    }
//}
    return set;
}

#include "common.h"

extern s32 func_00273CF8(void *);
extern s32 func_00273D48(void *);
extern s32 func_00273D98(s32, s32);

s32 func_00272630(s32 arg0) {
    s32 temp_s1;
    void *temp_s0;
    temp_s0 = arg0 + 0x18;
    temp_s1 = func_00273CF8(temp_s0);
    return func_00273D98(temp_s1 * func_00273D48(temp_s0), *((s32 *) (((u8 *) temp_s0) + 4)));
}

s32 func_00272678(s32 arg0, s32 arg1) {
    void *temp_s1;
    temp_s1 = arg0 + 0x18;
    return func_00273D98(func_00273CF8(temp_s1) * arg1, *((s32 *) (((u8 *) temp_s1) + 4)));
}

typedef struct {
    s32 key;
    void *data;
    s32 size;
} TexSlot;

extern void func_0025F000(void *);
extern void *func_0025F090(s32);
extern s32 func_00272AB8(s32);
extern void *memcpy(void *, const void *, s32);
extern void scePrintf(const char *, ...);
extern u32 D_002E8484;
extern TexSlot D_DBBEA0[];
extern char D_003FE428[];

void thBitBlt_Entry(s32 *tex, void *pixels) {
    s32 alloc = 1;
    s32 slot;
    s32 size;

    slot = func_00272AB8(*tex);
    size = func_00272630((s32) tex);
    if (slot != -1) {
        if (D_DBBEA0[slot].size < size) {
            func_0025F000(D_DBBEA0[slot].data);
        } else {
            alloc = 0;
        }
    } else {
        if (D_002E8484 < 0x14F) {
            slot = D_002E8484++;
        } else {
            scePrintf(D_003FE428, D_002E8484 + 1);
            D_002E8484++;
            return;
        }
    }
    D_DBBEA0[slot].key = *tex;
    D_DBBEA0[slot].size = size;
    if (alloc) {
        D_DBBEA0[slot].data = func_0025F090(size);
    }
    memcpy(D_DBBEA0[slot].data, pixels, size);
}

typedef struct {
    u32 key;
    void *data;
    s32 flags;
} Entry;

extern Entry D_00DBBEA0[];
extern u32 D_002E8484;
extern void func_0025F000(void *);

/* Release an entry and move the last one into its place. */
void func_00272820(u32 index) {
    u32 last;

    if (index < D_002E8484) {
        D_00DBBEA0[index].key = 0xFFFFFFFF;
        func_0025F000(D_00DBBEA0[index].data);
        D_00DBBEA0[index].data = 0;
        D_00DBBEA0[index].flags = 0;
        last = D_002E8484 - 1;
        if (index < last) {
            D_00DBBEA0[index].key = D_00DBBEA0[last].key;
            D_00DBBEA0[index].data = D_00DBBEA0[last].data;
            D_00DBBEA0[last].data = 0;
            D_00DBBEA0[index].flags = D_00DBBEA0[last].flags;
            D_00DBBEA0[last].key = 0xFFFFFFFF;
            D_00DBBEA0[last].flags = 0;
        }
        D_002E8484 = last;
    }
}

typedef struct  {
    u32 gbix;
    u8 pad4[0x30];
    s32 unk34;
    u8 pad38[0xC];
} Slot;
extern Slot *D_002E6D1C;
extern u32 D_002E6D20;
extern u32 D_002E6E34;
extern char D_003FE458[];
extern void scePrintf(const char *, ...);

Slot *func_00272918(u32 gbix) {
    u32 i;
    Slot *s;
    u32 key;
    s = D_002E6D1C;
    if (s == 0) {
        return 0;
    }
    for (i = 0; i < D_002E6D20; i++, s++) {
        if (s->gbix == gbix) {
            if (gbix == -1) {
                s->gbix = D_002E6E34--;
                s->unk34 = 0;
            }
            return s;
        }
    }
    for (i = 0, s = D_002E6D1C; i < D_002E6D20; i++, s++) {
        if (s->gbix == -1) {
            s->gbix = gbix;
            s->unk34 = 0;
            return s;
        }
    }
    scePrintf(D_003FE458, gbix);
    return 0;
}

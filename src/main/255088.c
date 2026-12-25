#include "fs.h"

void func_00255088(void) {
}

void func_00255090(void) {
}

s32 func_00255098(void) {
    return 0;
}

typedef struct W W;
typedef struct {
    W *owner;
    s32 handle;
    s32 unk8[0x11];
    s16 open;
    s16 unk4E;
    s32 unk50;
} E;
struct W {
    s32 count;
    u8 pad4[0xC];
    void *unk10;
    u8 pad14[0x8];
    volatile s32 unk1C; /* read by func_002550A0 */
    u8 pad20[0x18];
    s16 unk38;
    u8 pad3A[0x1080 - 0x3A];
    E file[1];
};
typedef struct {
    u8 pad[0x2C];
} X;
typedef struct {
    s32 unk0;
    s32 count;
    s32 pad[2];
    X x[1];
} H;
extern W *D_002E6AE0;
extern s32 D_0040A6CC;
extern char D_003FAD08[];
extern char D_003FAD10[];
extern s32 fsInit();
extern void *memset(void *, s32, u32);
extern s32 func_00254CD0(char *);
extern s32 fsDiscStatus(u8 *);
extern void func_00279E00(void);
extern void iopUpdate(void);

s32 func_002550A0(void) {
    if (D_0040A6CC != 0) {
        return D_002E6AE0->unk1C;
    }
    return 0;
}

s32 func_002550C8(s32 count, W *w, s32 entries, H *h) {
    u8 status[0x20];
    u8 scratch[0xC000];
    s32 i;
    s32 state;

    u8 *slots;

    slots = (u8 *)h + 0x10;
    fsInit(slots + (entries / 2) * 0x2C, scratch, D_003FAD08);
    memset(w, 0, count * 0x54 + 0x10F4);
    w->count = count;
    w->unk38 = 1;
    h->count = entries;
    w->unk10 = h;
    D_002E6AE0 = w;
    for (i = 0; i < count; i++) {
        D_002E6AE0->file[i].owner = D_002E6AE0;
    }
    D_0040A6CC = 0;
    func_00254CD0(D_003FAD10);
    while ((state = fsDiscStatus(status)) == 1) {
        func_00279E00();
        iopUpdate();
    }
    switch (state) {
    case 1:
        return -0x17;
    case 32:
    default:
        return -2;
    case 0:
    case 10:
    case 18:
        return 0;
    }
}

#include "common.h"

typedef struct {
    u8 *data;
    u8 *tags;
    s32 count;
    s32 wpos;
    s32 rpos;
    s32 frac;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x44 - 0x2C];
    s32 active;
    u64 unk48;
} R;
extern void func_00278AC0(void *, u32, s32, s32);
extern void func_00278A68(s32);

s32 func_00278C88(R *r) {
    s32 i;

    r->active = 1;
    r->wpos = 0;
    r->rpos = 0;
    r->frac = 0;
    r->unk48 = 0;
    r->unk1C = 0;
    r->unk20 = 0;
    r->unk24 = 0;
    r->unk28 = 0;
    for (i = 0; i < r->count; i++) {
        func_00278AC0(r->tags + i * 16, (u32)(r->data + i * 2048), 3, 0x80);
    }
    func_00278AC0(r->tags + i * 16, (u32)r->tags & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = (u32)r->data & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = (u32)r->tags & 0xFFFFFFF;
    *(volatile u32 *)0x1000F590 = 0x10000;
    func_00278A68(5);
    *(volatile u32 *)0x1000F590 = 0;
    __asm__ volatile("sync");
    return 1;
}


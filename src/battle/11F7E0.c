#include "common.h"

extern s32 func_001217A0(s32);
extern void func_00121848(s32);
extern void func_00121A68(s32, f32, f32, f32);
extern void func_00121AB0(s32, f32);
extern void func_00121B18(s32, f32, f32, f32, f32);
extern void func_00121B68(s32, f32, f32);

void func_0011F7E0(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 4));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((u8 *)(arg0) + 8)) = 0;
        temp_v0 = func_001217A0(0x10000);
        (*(s32 *)((u8 *)(arg0) + 0xC)) = temp_v0;
        func_00121A68(temp_v0, (*(f32 *)((u8 *)(arg0) + 0x20)), (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x28)));
        func_00121B18((*(s32 *)((u8 *)(arg0) + 0xC)), 1.0f, 5.0f, 0.2f, -0.2f);
        func_00121B68((*(s32 *)((u8 *)(arg0) + 0xC)), 128.0f, 256.0f);
        (*(f32 *)((u8 *)(arg0) + 0x20)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x20)) + ((((f32) (*(s32 (**)())0x101970)() * 0.000030517578f) - 0.5f) * 40.0f));
        (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x24)) + ((((f32) (*(s32 (**)())0x101970)() * 0.000030517578f) - 0.5f) * 40.0f));
        temp_f0 = (f32) (*(s32 (**)())0x101970)() * 0.000030517578f;
        (*(s32 *)((u8 *)(arg0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 4)) + 1);
        (*(f32 *)((u8 *)(arg0) + 0x28)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x28)) + ((temp_f0 - 0.5f) * 40.0f));
    case 1:
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 8)) + 1;
        (*(s32 *)((u8 *)(arg0) + 8)) = temp_v1_2;
        if (temp_v1_2 < 0x2A) {
            temp_f1 = 1.0f - ((f32) temp_v1_2 * 0.023809524f);
            (*(f32 *)((u8 *)(arg0) + 0x14)) = temp_f1;
            func_00121AB0((*(s32 *)((u8 *)(arg0) + 0xC)), temp_f1);
            return;
        }
        func_00121848((*(s32 *)((u8 *)(arg0) + 0xC)));
        (*(s32 *)((u8 *)(arg0) + 0)) = 0;
        return;
    }
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk10F748Sub;

typedef struct {
    u32 flags;
    u8 pad4[4];
    f32 x, y, z;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    f32 sx, sy, sz;
    Unk10F748Sub *sub;
} Unk10F748;

typedef struct {
    u8 pad0[0x14];
    f32 t;
    s32 unk18;
    s32 unk1C;
    f32 x, y, z;
} Unk16D2C8;

extern Unk10F748 *D_0016D4D8;
extern Unk10F748 *D_0016D4DC;

void func_0011F9C0(Unk16D2C8 *e) {
    f32 t = e->t;
    f32 inv;
    f32 half;
    Unk10F748 *o;
    {
        inv = 2.0f - t;
        half = (t / inv) * 0.5f;
        ((s32 (*)(Unk10F748 *)) *(s32 *)0x100A14)(D_0016D4DC);
        o = D_0016D4D8;
        o->x = e->x;
        o->unk18 = e->unk18;
        o->y = e->y;
        {
            s32 v = e->unk1C;
            Unk10F748Sub *sub = o->sub;
            sub->unk1C = v;
        }
        o->z = e->z;
        o->sz = inv;
        o->sy = inv;
        o->sx = inv;
        ((s32 (*)(f32, f32, f32)) *(s32 *)0x10334C)(half, half, half);
        ((void (*)(s32)) *(s32 *)0x103364)(0);
        ((void (*)(void)) *(s32 *)0x103370)();
        ((void (*)(Unk10F748 *)) *(s32 *)0x103304)(D_0016D4D8);
    }
}

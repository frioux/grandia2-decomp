#include "common.h"

extern void func_00255878(s32);
extern s32 D_40B760;
extern s32 D_40B7A0;

void func_00256498(void) {
}

void func_002564A0(void) {
}

void func_002564A8(void) {
}

void func_002564B0(void) {
}

void func_002564B8(void) {
}

void func_002564C0(void) {
}

void func_002564C8(void) {
}

void func_002564D0(void) {
}

void func_002564D8(void) {
}

void func_002564E0(void) {
}

void func_002564E8(void) {
}

s32 func_002564F0(void) {
    return 0;
}

void func_002564F8(void) {
}

void func_00256500(void) {
    s32 *var_v0;
    s32 *var_v1;
    s32 var_a0;

    var_v0 = &D_40B760;
    var_v1 = &D_40B7A0;
    var_a0 = 3;
    do {
        *(f32 *)((u8 *)(var_v1) + 0) = 1.0f;
        var_a0 -= 1;
        *(f32 *)((u8 *)(var_v0) + 0) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 4) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 4) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 8) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 8) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 0xC) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 0xC) = 1.0f;
        var_v1 += 4;
        var_v0 += 4;
    } while (var_a0 >= 0);
    func_00255878(var_a0);
}

typedef struct  {
    u8 pad0[8];
    s32 x;
    s32 y;
    u8 pad10[0x10];
    s32 unk20;
} Config;
typedef void (*Handler)(void);
typedef struct  {
    Handler handlers[17];
} Table;
extern Config D_0040A738;
extern Table **D_0040A71C;
extern s32 D_0040B820;
extern s32 movCurrentMovie;
extern s32 D_0040A724;
extern void func_00256350(void);
extern void func_00256358(void);
extern void func_00256360(void);
extern void func_00256368(void);
extern void func_00256370(void);
extern void func_00256378(void);
extern void func_00256380(void);
extern void func_00256438(void);
extern void func_00256470(void);
extern void func_00256480(void);
extern void func_00256490(void);
extern void func_00256498(void);
extern void func_002564A0(void);
extern void func_002564A8(void);
extern void func_002564B0(void);
extern void func_002564B8(void);
extern void func_002564C0(void);
extern void func_00256500(void);
extern void func_00277360(f32, f32);
extern void func_00277378(f32, f32);
extern void func_00277390(f32);
extern void func_002773A0(s32);

Table **func_00256558(Config *config) {
    Table *table;
    D_0040A738 = *config;
    {
        s32 flag;
        /* stored here and again below, to match the order the disc stores in */
        movCurrentMovie = 0;
        flag = D_0040A738.unk20;
        table = *D_0040A71C;
        D_0040B820 = flag;
        table->handlers[0] = func_00256350;
        table->handlers[1] = func_00256358;
        table->handlers[2] = func_00256360;
        table->handlers[3] = func_00256368;
        table->handlers[4] = func_00256370;
        table->handlers[5] = func_00256378;
        table->handlers[6] = func_00256380;
        table->handlers[7] = func_00256438;
        table->handlers[8] = func_00256470;
        table->handlers[9] = func_00256480;
        table->handlers[10] = func_00256490;
        table->handlers[11] = func_00256498;
        table->handlers[12] = func_002564A0;
        table->handlers[13] = func_002564A8;
        table->handlers[14] = func_002564B0;
        table->handlers[15] = func_002564B8;
        table->handlers[16] = func_002564C0;
        D_0040B820 = flag;
    }
    D_0040A724 = (movCurrentMovie = 0);
    func_00277360(0.0f, 0.0f);
    func_00277378(config->x, config->y);
    func_00277390(0.0f);
    func_002773A0(1);
    func_00256500();
    return D_0040A71C;
}

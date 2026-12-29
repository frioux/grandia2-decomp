#include "common.h"

extern void movUpdateColors(s32);
extern s32 movVertexColor;
extern s32 movVertexColorScale;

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

void movResetColors(void) {
    s32 *var_v0;
    s32 *var_v1;
    s32 var_a0;

    var_v0 = &movVertexColor;
    var_v1 = &movVertexColorScale;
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
    movUpdateColors(var_a0);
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
extern Config movConfig;
extern Table **movPlayerHandlePtr;
extern s32 movBlendMode;
extern s32 movPlayerStatus;
extern s32 movSizeCallback;
extern void func_00256350(void);
extern void func_00256358(void);
extern void func_00256360(void);
extern void func_00256368(void);
extern void func_00256370(void);
extern void func_00256378(void);
extern void movStartFile(void);
extern void movRequestStop(void);
extern void movGetStatus(void);
extern void movGetTime(void);
extern void movPause(void);
extern void func_00256498(void);
extern void func_002564A0(void);
extern void func_002564A8(void);
extern void func_002564B0(void);
extern void func_002564B8(void);
extern void func_002564C0(void);
extern void movResetColors(void);
extern void movPlayerSetPosition(f32, f32);
extern void movPlayerSetSize(f32, f32);
extern void movPlayerSetDepth(f32);
extern void movPlayerSetVisible(s32);

Table **movCreate(Config *config) {
    Table *table;
    movConfig = *config;
    {
        s32 flag;
        /* stored here and again below, to match the order the disc stores in */
        movPlayerStatus = 0;
        flag = movConfig.unk20;
        table = *movPlayerHandlePtr;
        movBlendMode = flag;
        table->handlers[0] = func_00256350;
        table->handlers[1] = func_00256358;
        table->handlers[2] = func_00256360;
        table->handlers[3] = func_00256368;
        table->handlers[4] = func_00256370;
        table->handlers[5] = func_00256378;
        table->handlers[6] = movStartFile;
        table->handlers[7] = movRequestStop;
        table->handlers[8] = movGetStatus;
        table->handlers[9] = movGetTime;
        table->handlers[10] = movPause;
        table->handlers[11] = func_00256498;
        table->handlers[12] = func_002564A0;
        table->handlers[13] = func_002564A8;
        table->handlers[14] = func_002564B0;
        table->handlers[15] = func_002564B8;
        table->handlers[16] = func_002564C0;
        movBlendMode = flag;
    }
    movSizeCallback = (movPlayerStatus = 0);
    movPlayerSetPosition(0.0f, 0.0f);
    movPlayerSetSize(config->x, config->y);
    movPlayerSetDepth(0.0f);
    movPlayerSetVisible(1);
    movResetColors();
    return movPlayerHandlePtr;
}

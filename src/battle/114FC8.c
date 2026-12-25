#include "common.h"
#include "battle.h"

extern void func_00109770(void);

void func_00114FC8(s32 arg0, s32 arg1) {
    if (arg1 == -0x17 || arg1 == -0x21) {
        func_00109770();
    }
}

typedef struct Player00114E50 Player00114E50;

typedef struct {
    u8 pad0[0x14];
    void (*destroy)(Player00114E50 *);
    void (*start)(Player00114E50 *, s32);
    void (*stop)(Player00114E50 *);
    s32 (*getStatus)(Player00114E50 *);
    u8 pad24[4];
    void (*setLoop)(Player00114E50 *, s32);
} PlayerFuncs00114E50;

struct Player00114E50 {
    PlayerFuncs00114E50 *funcs;
};

extern s32 D_00161894;
extern Player00114E50 *D_00161898;
extern void func_0010F570(void *);

typedef struct {
    s32 unk0;
    s32 size;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 workSize;
    s32 unk1C;
    s32 unk20;
} Params00114FF0;

extern s32 D_00161884;
extern Params00114FF0 D_16CB88;
extern void *func_0010F410(s32);
extern void func_00114F88(void);

void func_00114FF0(s32 file, s32 type) {
    if ((D_00161894 != 0) && (D_00161884 == 0)) {
        if (D_00161898 != 0) {
            func_0010F570(D_16CB88.buffer);
            D_00161898->funcs->stop(D_00161898);
            D_00161898->funcs->destroy(D_00161898);
        }
        ((s32 (*)(void *, s32, s32)) *(s32 *)0x10199C)(&D_16CB88, 0, sizeof(D_16CB88));
        D_16CB88.unk0 = 2;
        D_16CB88.unk1C = 1;
        D_16CB88.size = 0x258000;
        D_16CB88.unk20 = type;
        switch (type) {
            case 0:
            case 1:
            case 2:
                D_16CB88.width = 0x140;
                break;
            default:
                D_16CB88.width = 0x100;
                break;
        }
        D_16CB88.height = 0xF0;
        D_16CB88.unk10 = 4;
        D_16CB88.workSize = ((s32 (*)(Params00114FF0 *)) *(s32 *)0x101514)(&D_16CB88);
        D_16CB88.buffer = func_0010F410(D_16CB88.workSize);
        D_00161898 = ((Player00114E50 *(*)(Params00114FF0 *)) *(s32 *)0x10151C)(&D_16CB88);
        if (D_00161898 == 0) {
            while (1) {
            }
        }
        ((void (*)(Player00114E50 *, s32)) *(s32 *)0x1015A8)(D_00161898, 0);
        ((void (*)(void (*)(void), Player00114E50 **)) *(s32 *)0x101520)(func_00114F88, &D_00161898);
        D_00161898->funcs->setLoop(D_00161898, 1);
        ((void (*)(Player00114E50 *, s32)) *(s32 *)0x1015F4)(D_00161898, 0);
        D_00161898->funcs->start(D_00161898, file);
    }
}

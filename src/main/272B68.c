#include "common.h"

typedef struct {
    u32 id;
    u8 pad[0x30];
    s32 vram;
    u8 pad38[8];
    u16 refs;
} T;
extern s32 func_00272AB8(u32);
extern void func_00272820(s32);
extern void func_00270AE0(s32);
extern u32 *func_00271F90(u32);
extern void func_00272000(u32 *);
extern void func_00272B10(u32);

s32 func_00272B68(T *t, s32 force) {
    s32 i;
    u32 *e;

    if (t->id == 0xFFFFFFFF) {
        return 0;
    }
    if (force == 0 && t->refs != 0 && --t->refs != 0) {
        return 1;
    }
    if (t->vram == 0) {
        i = func_00272AB8(t->id);
        if (i != -1) {
            func_00272820(i);
        }
    } else {
        func_00270AE0(t->vram);
    }
    e = func_00271F90(t->id);
    if (e != 0) {
        func_00272000(e);
    }
    func_00272B10(t->id);
    return 1;
}

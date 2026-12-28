#include "common.h"

extern void func_00251060();
extern void func_00251568();
extern void func_00251E60(s32 *);
extern void func_002595D8(s32 *, s32);
extern void func_00259660(s32, s32);
extern void func_0025A028(s32 *);
extern void func_0025D268(s32 *, s32 *, s32, s32);
extern void EffSpawnModelEffects(s32);
extern s32 func_0025F090(s32);
extern s32 D_002AF3A8;
extern s32 D_002B3550;
extern s32 D_002B3560;
extern s32 D_002B35A4;
extern s32 D_003FA8E0;
extern s32 D_003FA8E8;

void func_00250678(void) {
    func_00251060();
    func_00251568();
}

void func_00250698(void) {
    s32 buffer;

    func_002595D8(&D_002B3560, 1);
    buffer = func_0025F090(0x20800);
    D_002B35A4 = buffer;
    func_00259660(buffer, 0x20000);
    func_00251E60(&D_003FA8E0);
    func_0025D268(&D_002B3550, &D_003FA8E8, 0, 0x800000);
    func_0025A028(&D_002AF3A8);
    EffSpawnModelEffects(D_002B35A4);
}

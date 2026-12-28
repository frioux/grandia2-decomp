#include "common.h"

extern s32 D_0023AED4;
extern s32 DebugGetMode();
extern void DebugMoveLeaderHeight();
extern void func_00212D90();
extern s32 func_00212DB8();
extern void func_00212E98(void *, s32);
extern void func_00212F50(void *, s32);
extern void func_00213230(void *, s32);
extern void *D_00239834;

void func_00213B58(void) {
    D_0023AED4 = 0;
}

void func_00213B68(void) {
    s32 temp_v0;

    temp_v0 = func_00212DB8();
    func_00212F50(D_00239834, temp_v0);
    func_00212E98(D_00239834, temp_v0);
    func_00213230(D_00239834, temp_v0);
    DebugMoveLeaderHeight();
    if ((*(s32 *)((u8 *)(D_00239834) + 8) & 0x200) && (DebugGetMode() == 0)) {
        func_00212D90();
    }
}

extern s32 D_002397F4;
extern s32 D_00249368;
extern s8 D_0023980D;
extern s32 gFieldPad;

extern s32 func_00212DB8(void);
extern void func_00212D90(void);
extern void func_00213218(void);
extern void func_00213290(s32, s32);
extern void func_00213AA8(s32);
extern void func_00213D58(void);
extern void func_00213F30(void);

void func_00213BF8(void) {
    s32 cam = func_00212DB8();

    do {
        if (D_002397F4 & 2) {
            func_00213218();
            break;
        }
        if (!(D_00249368 & 2)) {
            func_00212D90();
        }
    } while (0);
    func_00213290(gFieldPad, cam);
    func_00213AA8(cam);
    func_00213D58();
    if (D_0023980D != 0 && !(D_00249368 & 2)) {
        func_00213F30();
    }
}

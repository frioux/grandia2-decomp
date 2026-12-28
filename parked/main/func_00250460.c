/* levers best, score 285. */
#include "common.h"

extern u8 D_002B35B0[8];
extern s32 D_002B35A8;
extern s32 D_002AF388;
extern volatile s32 D_002AF38C;
extern u32 func_0025EF40(void);
extern void func_00250C98(s32, s32, s32);
extern void func_00256A58(void);
extern void njSetAspect(f32, f32);
extern void njSetVSyncFunction(void (*)(void));
extern void func_00250738(void);
extern void func_00250320(void);

void func_00250460(void) {
    f32 aspect;
    s32 mode;
    s32 i;
    {
        u8 *p = D_002B35B0 + 7;
        for (i = 7; i >= 0; i--) {
            *(p--) = 0;
        }
    }
    D_002AF388 = 0;
    D_002B35A8 = -1;
    switch (func_0025EF40()) {
        case 3:
        case 0:
            aspect = 0.5f;
            mode = 1;
            break;
        do {
        }
        while (0);
        case 2:
            aspect = 0.45f;
            mode = 0x30;
            break;
        default:
            aspect = 0.45f;
            mode = 0x10030;
            break;
    }
    func_00250C98(mode, 0, 1);
    func_00256A58();
    njSetAspect(1.0f, aspect);
    njSetVSyncFunction(func_00250738);
    func_00250320();
    D_002AF38C = 0;
    while (D_002AF38C < 6) {
    }
    njSetVSyncFunction(0);
}

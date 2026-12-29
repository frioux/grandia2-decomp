/* levers best, score 285. */
#include "common.h"

extern u8 vmsLcdShown[8];
extern s32 vmsLcdLastFrame;
extern s32 sysDemoMode;
extern volatile s32 sysBootVsyncCount;
extern u32 syCblCheckCable(void);
extern void sysSystemInit(s32, s32, s32);
extern void movReset(void);
extern void njSetAspect(f32, f32);
extern void njSetVSyncFunction(void (*)(void));
extern void sysBootVsyncHandler(void);
extern void sysSoundInit(void);

void sysUserInit(void) {
    f32 aspect;
    s32 mode;
    s32 i;
    {
        u8 *p = vmsLcdShown + 7;
        for (i = 7; i >= 0; i--) {
            *(p--) = 0;
        }
    }
    sysDemoMode = 0;
    vmsLcdLastFrame = -1;
    switch (syCblCheckCable()) {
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
    sysSystemInit(mode, 0, 1);
    movReset();
    njSetAspect(1.0f, aspect);
    njSetVSyncFunction(sysBootVsyncHandler);
    sysSoundInit();
    sysBootVsyncCount = 0;
    while (sysBootVsyncCount < 6) {
    }
    njSetVSyncFunction(0);
}

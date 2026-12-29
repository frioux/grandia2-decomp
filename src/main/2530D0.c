#include "common.h"

void func_002530D0(void) {
}

void func_002530D8(void) {
}

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 status;
    s32 unkC;
    s32 pad10[2];
    s32 unk18;
    s32 pad1C[3];
    s32 status1;
    s32 unk2C;
    s32 pad30[2];
    s32 unk38;
    s32 unk3C;
} C;
extern s32 mcInitialized;
extern C mcPortStatus;
extern void *memset(void *, s32, u32);
extern s32 sceMcInit(void);
extern s32 mcGetDiskInfo(s32, void *);

s32 mcInit(s32 a, s32 b, s32 c, void (*idle)(void)) {
    u8 info[0x40];
    if (mcInitialized == 0) {
        memset(&mcPortStatus, 0, 0x40);
        if (sceMcInit() != 0) {
            return -0x100;
        }
        if (idle != 0) {
            idle();
        }
        mcGetDiskInfo(0, info);
        mcGetDiskInfo(1, info);
        mcInitialized = 1;
        return 0;
    }
    if (idle != 0) {
        idle();
    }
    mcPortStatus.status = -1;
    mcPortStatus.unk18 = mcPortStatus.unkC;
    mcGetDiskInfo(0, info);
    mcPortStatus.status1 = -1;
    mcPortStatus.unk38 = mcPortStatus.unk2C;
    mcPortStatus.status = 0;
    mcGetDiskInfo(1, info);
    mcPortStatus.status1 = 0;
    return 0;
}

extern char D_40A240[];
extern s32 sceMcGetDir(s32, s32, s32, s32, s32, char *);
extern s32 sceMcSync(s32, s32 *, s32 *);

s32 mcFindFile(s32 a, s32 b) {
    s32 r;
    s32 cmd;
    s32 result;

    r = sceMcGetDir(a, 0, b, 0, 1, D_40A240);
    if (r < 0) {
        return -0xFB;
    }
    if (r != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == 0) {
        return -0xFB;
    }
    if (result == 1) {
        return 0;
    }
    if (result == -2) {
        return -0xFD;
    }
    if (result <= -0xB) {
        return -0xFF;
    }
    return -0xFB;
}

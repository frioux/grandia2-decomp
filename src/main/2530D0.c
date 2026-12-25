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
extern s32 D_002E6590;
extern C D_002E6530;
extern void *memset(void *, s32, u32);
extern s32 func_00297388(void);
extern s32 func_00252AD8(s32, void *);

s32 func_002530E0(s32 a, s32 b, s32 c, void (*idle)(void)) {
    u8 info[0x40];
    if (D_002E6590 == 0) {
        memset(&D_002E6530, 0, 0x40);
        if (func_00297388() != 0) {
            return -0x100;
        }
        if (idle != 0) {
            idle();
        }
        func_00252AD8(0, info);
        func_00252AD8(1, info);
        D_002E6590 = 1;
        return 0;
    }
    if (idle != 0) {
        idle();
    }
    D_002E6530.status = -1;
    D_002E6530.unk18 = D_002E6530.unkC;
    func_00252AD8(0, info);
    D_002E6530.status1 = -1;
    D_002E6530.unk38 = D_002E6530.unk2C;
    D_002E6530.status = 0;
    func_00252AD8(1, info);
    D_002E6530.status1 = 0;
    return 0;
}

extern char D_40A240[];
extern s32 func_00297D80(s32, s32, s32, s32, s32, char *);
extern s32 func_00297B08(s32, s32 *, s32 *);

s32 func_002531C8(s32 a, s32 b) {
    s32 r;
    s32 cmd;
    s32 result;

    r = func_00297D80(a, 0, b, 0, 1, D_40A240);
    if (r < 0) {
        return -0xFB;
    }
    if (r != 0) {
        return -1;
    }
    func_00297B08(0, &cmd, &result);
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

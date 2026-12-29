#include "common.h"

extern char D_003FD228[];
extern void scePrintf(char *);
extern char D_003FD248[];
extern char D_003FD268[];
extern char D_003FD288[];
extern char D_003FD2A8[];
extern char D_003FD2D0[];
extern char D_003FD2F0[];
extern char D_003FD310[];
extern char D_003FD340[];

void njCnkSetGaMultiSpotLight(void) {
    scePrintf(D_003FD228);
}

void njCnkSetGaMultiSpotLightAlpha(void) {
    scePrintf(D_003FD248);
}

void njCnkSetGaMultiSpotLightAngle(void) {
    scePrintf(D_003FD268);
}

void njCnkSetGaMultiSpotLightColor(void) {
    scePrintf(D_003FD288);
}

void njCnkSetGaMultiSpotLightMatrices(void) {
    scePrintf(D_003FD2A8);
}

void njCnkSetGaMultiSpotLightPoint(void) {
    scePrintf(D_003FD2D0);
}

void njCnkSetGaMultiSpotLightRange(void) {
    scePrintf(D_003FD2F0);
}

void njCnkSetGaMultiSpotLightSpecularIntensity(void) {
    scePrintf(D_003FD310);
}

void njCnkSetGaMultiSpotLightVector(void) {
    scePrintf(D_003FD340);
}

void func_0025E170(void) {
}

void func_0025E178(void) {
}

void func_0025E180(void) {
}

void func_0025E188(void) {
}

void func_0025E190(void) {
}

void func_0025E198(void) {
}

void func_0025E1A0(void) {
}

void func_0025E1A8(void) {
}

void func_0025E1B0(void) {
}

void func_0025E1B8(void) {
}

void func_0025E1C0(void) {
}

void func_0025E1C8(void) {
}

void func_0025E1D0(void) {
}

void func_0025E1D8(void) {
}

void func_0025E1E0(void) {
}

void func_0025E1E8(void) {
}

void func_0025E1F0(void) {
}

void func_0025E1F8(void) {
}

void func_0025E200(void) {
}

void func_0025E208(void) {
}

void func_0025E210(void) {
}

void func_0025E218(void) {
}

void func_0025E220(void) {
}

void func_0025E228(void) {
}

void func_0025E230(void) {
}

void func_0025E238(void) {
}

void func_0025E240(void) {
}

void func_0025E248(void) {
}

void func_0025E250(void) {
}

void func_0025E258(void) {
}

void func_0025E260(void) {
}

void func_0025E268(void) {
}

void func_0025E270(void) {
}

void func_0025E278(void) {
}

void func_0025E280(void) {
}

void func_0025E288(void) {
}

void func_0025E290(void) {
}

void func_0025E298(void) {
}

void func_0025E2A0(void) {
}

void func_0025E2A8(void) {
}

void func_0025E2B0(void) {
}

void func_0025E2B8(void) {
}

void func_0025E2C0(void) {
}

void func_0025E2C8(void) {
}

void func_0025E2D0(void) {
}

void func_0025E2D8(void) {
}

void func_0025E2E0(void) {
}

void func_0025E2E8(void) {
}

void func_0025E2F0(void) {
}

void func_0025E2F8(void) {
}

void func_0025E300(void) {
}

void func_0025E308(void) {
}

void func_0025E310(void) {
}

void func_0025E318(void) {
}

void func_0025E320(void) {
}

void func_0025E328(void) {
}

void func_0025E330(void) {
}

void func_0025E338(void) {
}

void func_0025E340(void) {
}

typedef struct {
    s16 state;
    s16 kind;
    u16 buttons;
    s8 rx, ry, lx, ly;
    u8 press[12];
    u8 pad16[2];
    s32 connected;
    u8 pad1C[4];
} P;
extern s32 scePadRead(s32, s32, u8 *);

static inline s32 dead(s8 v) {
    return v < 0 ? -v : v;
}

u32 pdReadPad(P *p, s32 port) {
    u8 buf[0x20];
    s32 i;

    if (scePadRead(port, 0, buf) == 0) {
        return 0;
    }
    if (buf[0] == 0) {
        p->buttons = ~((buf[2] << 8) | buf[3]);
        p->rx = buf[4] + 0x80;
        p->ry = buf[5] + 0x80;
        p->lx = buf[6] + 0x80;
        p->ly = buf[7] + 0x80;
        if (dead(p->lx) <= 0x20) {
            p->lx = 0;
        }
        if (dead(p->ly) <= 0x20) {
            p->ly = 0;
        }
        if (dead(p->rx) <= 0x20) {
            p->rx = 0;
        }
        if (dead(p->ry) <= 0x20) {
            p->ry = 0;
        }
        for (i = 0; i < 12; i++) {
            p->press[i] = buf[8 + i];
        }
    }
    return buf[1] >> 4;
}

extern u8 pdActAlign[];
s32 scePadGetState(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadInfoPressMode(s32, s32);
s32 scePadInfoAct(s32, s32, s32, s32);
s32 scePadSetActAlign(s32, s32, u8 *);
s32 scePadEnterPressMode(s32, s32);
s32 scePadGetReqState(s32, s32);

/* step the set-up of a controller and read it */
void pdUpdatePad(P *pad, s32 port) {
    s32 state;
    s32 mode;
    s32 current;
    s32 i;
    s32 kind;

    state = scePadGetState(port, 0);
    if (state == 0) {
        pad->state = 0;
    }
    switch (pad->state) {
    case 0:
        if (state != 6 && state != 2) {
            pad->connected = 0;
            break;
        }
        pad->connected = 1;
        mode = scePadInfoMode(port, 0, 1, 0);
        if (mode == 0) {
            break;
        }
        current = scePadInfoMode(port, 0, 2, 0);
        if (current > 0) {
            mode = current;
        }
        if (mode == 4) {
            pad->state = 0x28;
        } else if (mode == 7) {
            pad->state = 0x46;
        }
        break;
    case 0x28:
        if (scePadInfoMode(port, 0, 2, 0) == 0) {
            pad->state = 0x63;
            break;
        }
        pad->state++;
    case 0x29:
        if (scePadSetMainMode(port, 0, 1, 3) == 1) {
            pad->state++;
        }
        break;
    case 0x2A:
        if (scePadGetState(port, 0) != 5) {
            pad->state = 0;
        }
        break;
    case 0x46:
        if (scePadInfoPressMode(port, 0) == 1) {
            pad->state = 0x4C;
            break;
        }
        if (scePadInfoAct(port, 0, -1, 0) == 0) {
            pad->state = 0x63;
        }
        pdActAlign[0] = 0;
        pdActAlign[1] = 1;
        for (i = 2; i < 6; i++) {
            pdActAlign[i] = 0xFF;
        }
        if (scePadSetActAlign(port, 0, pdActAlign) != 0) {
            pad->state++;
        }
        break;
    case 0x47:
        if (scePadGetState(port, 0) != 5) {
            pad->state = 0x63;
        }
        break;
    case 0x4C:
        if (scePadEnterPressMode(port, 0) == 1) {
            pad->state++;
        }
        break;
    case 0x4D:
        if (scePadGetReqState(port, 0) == 1) {
            pad->state--;
        }
        if (scePadGetReqState(port, 0) == 0) {
            pad->state = 0x63;
        }
        break;
    default:
        if (state != 6 && state != 2) {
            break;
        }
        kind = pdReadPad(pad, port);
        if (kind == 0) {
            break;
        }
        if (pad->kind != 0 && pad->kind != kind) {
            pad->state = 0;
            kind = 0;
        }
        pad->kind = kind;
        if (pad->state == 0) {
            break;
        }
        if (kind != 7 && kind != 5) {
            if (pad->buttons & 0x1000) {
                pad->ly = -0x80;
            } else if (pad->buttons & 0x4000) {
                pad->ly = 0x7F;
            } else {
                pad->ly = 0;
            }
            if (pad->buttons & 0x8000) {
                pad->lx = -0x80;
            } else if (pad->buttons & 0x2000) {
                pad->lx = 0x7F;
            } else {
                pad->lx = 0;
            }
        }
        if (scePadInfoPressMode(port, 0) != 1) {
            if (pad->buttons & 4) {
                pad->press[8] = 0xFF;
            } else {
                pad->press[8] = 0;
            }
            if (pad->buttons & 8) {
                pad->press[9] = 0xFF;
            } else {
                pad->press[9] = 0;
            }
        }
        break;
    }
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 up;
    u32 pressed;
    u32 released;
    u16 lowRumble;
    u16 highRumble;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[8];
    u32 previous;
    u8 pad30[4];
} State;
extern P D_0040D380[];
extern State pdPeripherals[];

/* Read the four controllers and work out what was pressed and released. */
void pdExecServer(void) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        u32 held;
        pdUpdatePad(&D_0040D380[i], i);
        if (D_0040D380[i].connected == 0) {
            D_0040D380[i].buttons = 0;
            D_0040D380[i].rx = 0;
            D_0040D380[i].ry = 0;
            D_0040D380[i].lx = 0;
            D_0040D380[i].ly = 0;
            for (j = 0; j < 12; j++) {
                D_0040D380[i].press[j] = 0;
            }
        }
        held = 0;
        if (D_0040D380[i].buttons & 0x1000) {
            held |= 0x10;
        }
        if (D_0040D380[i].buttons & 0x4000) {
            held |= 0x20;
        }
        if (D_0040D380[i].buttons & 0x8000) {
            held |= 0x40;
        }
        if (D_0040D380[i].buttons & 0x2000) {
            held |= 0x80;
        }
        if (D_0040D380[i].buttons & 0x10) {
            held |= 0x200;
        }
        if (D_0040D380[i].buttons & 0x80) {
            held |= 0x400;
        }
        if (D_0040D380[i].buttons & 0x40) {
            held |= 4;
        }
        if (D_0040D380[i].buttons & 0x20) {
            held |= 2;
        }
        if (D_0040D380[i].buttons & 0x800) {
            held |= 8;
        }
        if (D_0040D380[i].buttons & 4) {
            held |= 0x20000;
        }
        if (D_0040D380[i].buttons & 8) {
            held |= 0x10000;
        }
        if (D_0040D380[i].buttons & 1) {
            held |= 0x4001;
        }
        if (D_0040D380[i].buttons & 2) {
            held |= 0x8800;
        }
        if (D_0040D380[i].buttons & 0x100) {
            held |= 0x100;
        }
        if (D_0040D380[i].buttons & 0x200) {
            held |= 0x1000;
        }
        if (D_0040D380[i].buttons & 0x400) {
            held |= 0x2000;
        }
        pdPeripherals[i].previous = pdPeripherals[i].held;
        pdPeripherals[i].held = held;
        pdPeripherals[i].up = ~held;
        pdPeripherals[i].pressed = held & (held ^ pdPeripherals[i].previous);
        pdPeripherals[i].released = pdPeripherals[i].previous & (held ^ pdPeripherals[i].previous);
        pdPeripherals[i].lowRumble = (D_0040D380[i].press[9] * 3) + 15;
        if (pdPeripherals[i].lowRumble >= 0x100) {
            pdPeripherals[i].lowRumble = 0xFF;
        }
        pdPeripherals[i].highRumble = (D_0040D380[i].press[8] * 3) + 15;
        if (pdPeripherals[i].highRumble >= 0x100) {
            pdPeripherals[i].highRumble = 0xFF;
        }
        pdPeripherals[i].f1C = D_0040D380[i].lx;
        pdPeripherals[i].f1E = D_0040D380[i].ly;
        pdPeripherals[i].f20 = D_0040D380[i].rx;
        pdPeripherals[i].f22 = D_0040D380[i].ry;
    }
}

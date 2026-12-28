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
} P;
extern s32 scePadRead(s32, s32, u8 *);

static inline s32 dead(s8 v) {
    return v < 0 ? -v : v;
}

u32 func_0025E348(P *p, s32 port) {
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

extern u8 D_0040D400[];
s32 scePadGetState(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadInfoPressMode(s32, s32);
s32 scePadInfoAct(s32, s32, s32, s32);
s32 scePadSetActAlign(s32, s32, u8 *);
s32 scePadEnterPressMode(s32, s32);
s32 scePadGetReqState(s32, s32);

/* step the set-up of a controller and read it */
void func_0025E478(P *pad, s32 port) {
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
        D_0040D400[0] = 0;
        D_0040D400[1] = 1;
        for (i = 2; i < 6; i++) {
            D_0040D400[i] = 0xFF;
        }
        if (scePadSetActAlign(port, 0, D_0040D400) != 0) {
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
        kind = func_0025E348(pad, port);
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

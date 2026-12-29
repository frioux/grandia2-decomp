/* The controllers (pd): setting them up, reading them and their actuators. */
/* pd_pad.h gives callers a byte port; the definition takes a word */
#define pdGetPeripheral pdGetPeripheralByByte
#include "pd_pad.h"
#undef pdGetPeripheral

typedef struct {
    s16 state;
    s16 kind;
    u16 buttons;
    s8 rx;
    s8 ry;
    s8 lx;
    s8 ly;
    u8 press[12];
    u8 unk16[0x2];
    s32 connected;
    u8 unk1C[0x4];
} P;

extern s32 scePadRead(s32, s32, u8 *);
extern u8 pdActAlign[];
s32 scePadGetState(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadInfoPressMode(s32, s32);
s32 scePadInfoAct(s32, s32, s32, s32);
s32 scePadSetActAlign(s32, s32, u8 *);
s32 scePadEnterPressMode(s32, s32);
s32 scePadGetReqState(s32, s32);
extern P pdPadData[];
extern Peripheral pdPeripherals[];
extern u8 pdPeripheralPort1[];
extern u8 pdPeripheralPort2[];
extern u8 pdPeripheralNone[];
extern void scePadInit(s32);
extern void scePadPortOpen(s32, s32, s32 *);
extern void memset(s32 *, s32, s32);
extern s32 D_40D408;
extern s32 D_40D6C0;

/* a stick this near the middle counts as centred */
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

/* Read the four controllers and work out what was pressed and released. */
void pdExecServer(void) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        u32 held;
        pdUpdatePad(&pdPadData[i], i);
        if (pdPadData[i].connected == 0) {
            pdPadData[i].buttons = 0;
            pdPadData[i].rx = 0;
            pdPadData[i].ry = 0;
            pdPadData[i].lx = 0;
            pdPadData[i].ly = 0;
            for (j = 0; j < 12; j++) {
                pdPadData[i].press[j] = 0;
            }
        }
        held = 0;
        if (pdPadData[i].buttons & 0x1000) {
            held |= 0x10;
        }
        if (pdPadData[i].buttons & 0x4000) {
            held |= 0x20;
        }
        if (pdPadData[i].buttons & 0x8000) {
            held |= 0x40;
        }
        if (pdPadData[i].buttons & 0x2000) {
            held |= 0x80;
        }
        if (pdPadData[i].buttons & 0x10) {
            held |= 0x200;
        }
        if (pdPadData[i].buttons & 0x80) {
            held |= 0x400;
        }
        if (pdPadData[i].buttons & 0x40) {
            held |= 4;
        }
        if (pdPadData[i].buttons & 0x20) {
            held |= 2;
        }
        if (pdPadData[i].buttons & 0x800) {
            held |= 8;
        }
        if (pdPadData[i].buttons & 4) {
            held |= 0x20000;
        }
        if (pdPadData[i].buttons & 8) {
            held |= 0x10000;
        }
        if (pdPadData[i].buttons & 1) {
            held |= 0x4001;
        }
        if (pdPadData[i].buttons & 2) {
            held |= 0x8800;
        }
        if (pdPadData[i].buttons & 0x100) {
            held |= 0x100;
        }
        if (pdPadData[i].buttons & 0x200) {
            held |= 0x1000;
        }
        if (pdPadData[i].buttons & 0x400) {
            held |= 0x2000;
        }
        pdPeripherals[i].old = pdPeripherals[i].on;
        pdPeripherals[i].on = held;
        pdPeripherals[i].off = ~held;
        pdPeripherals[i].press = held & (held ^ pdPeripherals[i].old);
        pdPeripherals[i].release = pdPeripherals[i].old & (held ^ pdPeripherals[i].old);
        pdPeripherals[i].r = (pdPadData[i].press[9] * 3) + 15;
        if (pdPeripherals[i].r >= 0x100) {
            pdPeripherals[i].r = 0xFF;
        }
        pdPeripherals[i].l = (pdPadData[i].press[8] * 3) + 15;
        if (pdPeripherals[i].l >= 0x100) {
            pdPeripherals[i].l = 0xFF;
        }
        pdPeripherals[i].x1 = pdPadData[i].lx;
        pdPeripherals[i].y1 = pdPadData[i].ly;
        pdPeripherals[i].x2 = pdPadData[i].rx;
        pdPeripherals[i].y2 = pdPadData[i].ry;
    }
}

void func_0025EAB0(void) {
}

void pdExitPeripheral(void) {
}

void func_0025EAC0(void) {
}

void func_0025EAC8(void) {
}

Peripheral *pdGetPeripheral(u32 i) {
    switch (i) {
        case 0:
            return pdPeripherals;
        case 6:
            return (Peripheral *)pdPeripheralPort1;
        case 12:
            return (Peripheral *)pdPeripheralPort2;
        case 18:
            return (Peripheral *)pdPeripheralNone;
    }
}

void func_0025EB38(void) {
}

void func_0025EB40(void) {
}

void func_0025EB48(void) {
}

void func_0025EB50(void) {
}

void func_0025EB58(void) {
}

void func_0025EB60(void) {
}

void func_0025EB68(void) {
}

void func_0025EB70(void) {
}

void func_0025EB78(void) {
}

void func_0025EB80(void) {
}

void func_0025EB88(void) {
}

void func_0025EB90(void) {
}

void pdInitPeripheral(void) {
    s32 *temp_a2;
    s32 *var_s0;
    int new_var; /* from the permuter: the 1 held in a variable is what gets the registers right */
    s32 *var_s1;
    s32 *var_s4;
    s32 temp_a0;
    s32 var_s2;
    var_s2 = 0;
    memset((s32 *)pdPeripherals, 0, 0xD0);
    scePadInit(0);
    var_s1 = (s32 *)pdPeripherals;
    var_s0 = &D_40D408;
    var_s4 = &D_40D6C0;
    do {
        *((s32 **) (((u8 *) var_s1) + 0x30)) = var_s0;
        temp_a0 = var_s2;
        temp_a2 = var_s4;
        new_var = 1;
        *((s8 *) (((u8 *) var_s0) + 0x10)) = new_var;
        *((s8 *) (((u8 *) var_s0) + 0x11)) = 2;
        *((s8 *) (((u8 *) var_s0) + 0x12)) = 0;
        var_s2 += new_var;
        *((s8 *) (((u8 *) var_s0) + 0x13)) = 0;
        var_s4 += 64;
        *((s8 *) (((u8 *) var_s0) + 0x14)) = 0;
        *((s8 *) (((u8 *) var_s0) + 0x34)) = 0;
        *((s32 *) (((u8 *) var_s0) + 0)) = new_var;
        *((s16 *) (((u8 *) var_s0) + 0x74)) = 0;
        *((s16 *) (((u8 *) var_s0) + 0x76)) = 0;
        *((s32 *) (((u8 *) var_s1) + 0)) = new_var;
        var_s0 += 30;
        *((s32 *) (((u8 *) var_s1) + 4)) = 0xFFFFF;
        *((s32 *) (((u8 *) var_s1) + 0x24)) = 0;
        scePadPortOpen(temp_a0, 0, temp_a2);
        var_s1 += 13;
    }
    while (var_s2 < 4);
}

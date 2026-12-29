#include "common.h"

typedef struct {
    s32 unk0;
    u32 flags;
    u32 pressed;
    s32 unkC;
    u32 repeat;
    s32 unk14;
    u16 unk18;
    u16 unk1A;
    s16 x;
    s16 y;
    s16 unk20;
    s16 unk22;
    u8 pad24[0xC];
    s32 *state;
} Pad;

extern void padRepeatSet(s32, s32);
extern s32 padSwapTriggers;
extern s32 vmsLcdFrame;
extern u32 D_002E4F38;
extern Pad *padRepeatLast;
extern s32 padRepeatDelay;
extern s32 padRepeatInterval;
extern s32 padRepeatTimer;
extern u32 padRepeatHeld;

void padRepeatInit(void) {
    s32 var_v0;
    padSwapTriggers = 0;
    vmsLcdFrame = 0;
    D_002E4F38 = 0xFFFFFFFF;
    padRepeatSet(0xF, 6);
    var_v0 = 7;
    do {
        var_v0 -= 1;
    }
    while (var_v0 >= 0);
}

void padRepeatSet(s32 arg0, s32 arg1) {
    padRepeatLast = (Pad *) 0xFFFFFFFF;
    padRepeatDelay = arg0;
    padRepeatInterval = arg1;
    padRepeatTimer = arg0;
    padRepeatHeld = 0;
}

extern Pad padPeripheral;
extern u8 padPortIds;
extern s32 sysDemoMode;
extern Pad *pdGetPeripheral(u8);
extern void syBtExit(void);
extern void func_002515F8(s32);
extern void padStickToButtons(s16, s16, u32 *, u32 *);

Pad *padGetPeripheral(Pad *owner) {
    u32 extra[2];
    Pad *pad;
    s32 kind;
    extra[0] = 0;
    extra[1] = 0;
    if (sysDemoMode != 0) {
        pad = pdGetPeripheral(padPortIds);
        if ((pad->pressed & 0x60E) == 0x60E) {
            syBtExit();
        }
    } else {
        s32 bad;

        pad = pdGetPeripheral(padPortIds);
        bad = 0;
        if ((pad->flags & 0xF06FE) != 0xF06FE) {
            bad = 1;
        }
        if (*pad->state != 1) {
            bad = 1;
        }
        if (!bad) {
            goto run;
        }
    }
    padPeripheral.pressed = 0;
    padPeripheral.unkC = 0;
    padPeripheral.repeat = 0;
    padPeripheral.unk14 = 0;
    padPeripheral.unk18 = 0;
    padPeripheral.unk1A = 0;
    padPeripheral.x = 0;
    padPeripheral.y = 0;
    padPeripheral.unk20 = 0;
    padPeripheral.unk22 = 0;
    return &padPeripheral;
    run:
    func_002515F8(0);
    if (kind == 4) {
        func_002515F8(1);
        return pad;
    }
    padPeripheral = *pad;
    padStickToButtons(pad->x, pad->y, &extra[0], &extra[1]);
    padPeripheral.repeat |= extra[0];
    padPeripheral.pressed |= extra[1];
    if (owner != 0) {
        if (padRepeatLast != owner) {
            padRepeatTimer = padRepeatDelay;
            padRepeatHeld = 0;
        }
        if ((padPeripheral.pressed != 0) && ((padRepeatHeld & 0xF0) == (padPeripheral.pressed & 0xF0))) {
            if ((--padRepeatTimer) == 0) {
                padPeripheral.repeat = padRepeatHeld & 0xF0;
                padRepeatTimer = padRepeatInterval;
            }
        } else {
            padRepeatTimer = padRepeatDelay;
        }
        padRepeatHeld = padPeripheral.pressed & 0xF0;
    }
    padRepeatLast = owner;
    if (padSwapTriggers & 1) {
        u16 t = padPeripheral.unk18;
        padPeripheral.unk18 = padPeripheral.unk1A;
        padPeripheral.unk1A = t;
    }
    return &padPeripheral;
}

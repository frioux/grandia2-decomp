/*
 * The first controller with the game's own additions (stick as direction
 * buttons, key repeat, swapped triggers) and the memory cards' LCD screens.
 */
#include "pd_pad.h"

extern s32 padSwapTriggers;
extern u32 D_002E4F38;
extern void *padRepeatLast;
extern s32 padRepeatDelay;
extern s32 padRepeatInterval;
extern s32 padRepeatTimer;
extern u32 padRepeatHeld;
extern s32 padStickPrevButtons;
extern Peripheral padPeripheral;
extern u8 padPortIds[];
extern s32 sysDemoMode;
extern s32 sysVmsWarningEnabled;
extern s32 vmsLcdFrame;
extern s32 vmsLcdLastFrame;
extern u8 vmsLcdShown[];
extern u8 vmsLcdHandles[];

extern void syBtExit(void);
extern s32 D_002AF3A0;
extern s32 pdVmsLcdIsReady(s32);
extern s32 pdVmsLcdWrite(s32 handle, void *image);
extern s32 sysWarningScreen(s32);

void padRepeatSet(s32 delay, s32 interval);
void padStickToButtons(s16 x, s16 y, u32 *press, u32 *on);
void func_002515F8(s32 value);

void padRepeatInit(void) {
    s32 i;

    padSwapTriggers = 0;
    vmsLcdFrame = 0;
    D_002E4F38 = 0xFFFFFFFF;
    padRepeatSet(0xF, 6);
    for (i = 7; i >= 0; i--) {
    }
}

/* Frames before a held direction repeats, and between repeats. */
void padRepeatSet(s32 delay, s32 interval) {
    padRepeatLast = (void *)0xFFFFFFFF;
    padRepeatDelay = delay;
    padRepeatInterval = interval;
    padRepeatTimer = delay;
    padRepeatHeld = 0;
}

/* The first controller, or a blank one while it is not a whole controller.
 * Each screen passes its own owner, so that a repeat does not carry over. */
Peripheral *padGetPeripheral(void *owner) {
    u32 extra[2];
    Peripheral *pad;
    s32 kind;
    extra[0] = 0;
    extra[1] = 0;
    if (sysDemoMode != 0) {
        pad = pdGetPeripheral(padPortIds[0]);
        if ((pad->on & 0x60E) == 0x60E) {
            syBtExit();
        }
    } else {
        s32 bad;

        pad = pdGetPeripheral(padPortIds[0]);
        bad = 0;
        if ((pad->support & 0xF06FE) != 0xF06FE) {
            bad = 1;
        }
        if (pad->info->type != 1) {
            bad = 1;
        }
        if (!bad) {
            goto run;
        }
    }
    padPeripheral.on = 0;
    padPeripheral.off = 0;
    padPeripheral.press = 0;
    padPeripheral.release = 0;
    padPeripheral.r = 0;
    padPeripheral.l = 0;
    padPeripheral.x1 = 0;
    padPeripheral.y1 = 0;
    padPeripheral.x2 = 0;
    padPeripheral.y2 = 0;
    return &padPeripheral;
    run:
    func_002515F8(0);
    if (kind == 4) {
        func_002515F8(1);
        return pad;
    }
    padPeripheral = *pad;
    padStickToButtons(pad->x1, pad->y1, &extra[0], &extra[1]);
    padPeripheral.press |= extra[0];
    padPeripheral.on |= extra[1];
    if (owner != 0) {
        if (padRepeatLast != owner) {
            padRepeatTimer = padRepeatDelay;
            padRepeatHeld = 0;
        }
        if ((padPeripheral.on != 0) && ((padRepeatHeld & 0xF0) == (padPeripheral.on & 0xF0))) {
            if ((--padRepeatTimer) == 0) {
                padPeripheral.press = padRepeatHeld & 0xF0;
                padRepeatTimer = padRepeatInterval;
            }
        } else {
            padRepeatTimer = padRepeatDelay;
        }
        padRepeatHeld = padPeripheral.on & 0xF0;
    }
    padRepeatLast = owner;
    if (padSwapTriggers & 1) {
        u16 t = padPeripheral.r;
        padPeripheral.r = padPeripheral.l;
        padPeripheral.l = t;
    }
    return &padPeripheral;
}

/* The left stick past half way counts as the direction buttons. */
void padStickToButtons(s16 x, s16 y, u32 *press, u32 *on) {
    if ((u16)(x + 0x80) >= 0x100) {
        x = 0;
    }
    if ((u16)(y + 0x80) >= 0x100) {
        y = 0;
    }
    if (x > 0x40) {
        *on |= 0x80;
    }
    if (x < -0x40) {
        *on |= 0x40;
    }
    if (y > 0x40) {
        *on |= 0x20;
    }
    if (y < -0x40) {
        *on |= 0x10;
    }
    *press = *on & ~padStickPrevButtons;
    padStickPrevButtons = *on;
}

/* Writes the current animation frame to each memory card screen that is new
 * or shows another frame. */
void vmsLcdUpdate(u8 *images) {
    s32 ready;
    s32 frame;
    s32 offset;
    u32 i;

    frame = vmsLcdFrame;
    offset = frame * 0xC0;
    for (i = 0; i < 8; i++) {
        ready = pdVmsLcdIsReady(vmsLcdHandles[i]);
        if (ready == 1) {
            Peripheral *port = pdGetPeripheral(padPortIds[i >> 1]);
            s32 type = port->info->type;

            if (type == ready && (port->support & 0xF06FE) == 0xF06FE) {
                if (vmsLcdShown[i] == 0) {
                    vmsLcdShown[i] = type;
                    pdVmsLcdWrite(vmsLcdHandles[i], images + offset);
                } else if (vmsLcdLastFrame != frame) {
                    pdVmsLcdWrite(vmsLcdHandles[i], images + offset);
                }
            }
        } else {
            vmsLcdShown[i] = 0;
        }
    }
    vmsLcdLastFrame = frame;
}

/* The warning screen, if it is switched on and there is no memory card. */
s32 sysCheckVmsWarning(void) {
    s32 i;
    s32 n;

    if (sysVmsWarningEnabled == 0) {
        return 0;
    }
    n = 0;
    for (i = 0; i < 8; i++) {
        if (pdVmsLcdIsReady(vmsLcdHandles[i]) == 1) {
            n++;
        }
    }
    if (n == 0) {
        return sysWarningScreen(0);
    }
    return 0;
}

/* Set to whether the game is being given the pad's own report. */
void func_002515F8(s32 value) {
    D_002AF3A0 = value;
}

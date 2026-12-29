/*
 * The first controller with the game's own additions (stick as direction
 * buttons, key repeat, swapped triggers) and the memory cards' LCD screens.
 */
#include "pd_pad.h"
#include "system.h"

extern s32 padSwapTriggers; /* bit 0 */
extern u32 D_002E4F38;
extern void *padRepeatLast; /* the last call's owner */
extern s32 padRepeatDelay;
extern s32 padRepeatInterval;
extern s32 padRepeatTimer;
extern u32 padRepeatHeld;
extern s32 padStickPrevButtons;
extern PDS_PERIPHERAL padPeripheral;
extern u8 padPortIds[];
extern u8 vmsLcdHandles[];

extern s32 padRawReport;
extern s32 pdVmsLcdIsReady(s32 handle);
extern s32 pdVmsLcdWrite(s32 handle, void *image);

void padRepeatSet(s32 delay, s32 interval);
void padStickToButtons(s16 x, s16 y, u32 *press, u32 *on);
void padSetRawReport(s32 value);

#define PAD_REPEAT_BUTTONS (PDD_DGT_KU | PDD_DGT_KD | PDD_DGT_KL | PDD_DGT_KR)

/* a memory card screen's picture, in bytes */
#define VMS_LCD_IMAGE_SIZE 0xC0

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
PDS_PERIPHERAL *padGetPeripheral(void *owner) {
    u32 stick[2]; /* press, on */
    PDS_PERIPHERAL *pad;
    s32 kind;
    stick[0] = 0;
    stick[1] = 0;
    if (sysDemoMode != 0) {
        pad = pdGetPeripheral(padPortIds[0]);
        if ((pad->on & PAD_SOFT_RESET) == PAD_SOFT_RESET) {
            syBtExit();
        }
    } else {
        s32 bad;

        pad = pdGetPeripheral(padPortIds[0]);
        bad = 0;
        if ((pad->support & PAD_SUPPORT_CONTROLLER) != PAD_SUPPORT_CONTROLLER) {
            bad = 1;
        }
        if (pad->info->type != PDD_DEVTYPE_CONTROLLER) {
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
    padSetRawReport(0);
    /* kind is never set: the disc tests a register nothing wrote */
    if (kind == 4) {
        padSetRawReport(1);
        return pad;
    }
    padPeripheral = *pad;
    padStickToButtons(pad->x1, pad->y1, &stick[0], &stick[1]);
    padPeripheral.press |= stick[0];
    padPeripheral.on |= stick[1];
    if (owner != 0) {
        if (padRepeatLast != owner) {
            padRepeatTimer = padRepeatDelay;
            padRepeatHeld = 0;
        }
        if ((padPeripheral.on != 0) && ((padRepeatHeld & PAD_REPEAT_BUTTONS) == (padPeripheral.on & PAD_REPEAT_BUTTONS))) {
            if ((--padRepeatTimer) == 0) {
                padPeripheral.press = padRepeatHeld & PAD_REPEAT_BUTTONS;
                padRepeatTimer = padRepeatInterval;
            }
        } else {
            padRepeatTimer = padRepeatDelay;
        }
        padRepeatHeld = padPeripheral.on & PAD_REPEAT_BUTTONS;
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
        *on |= PDD_DGT_KR;
    }
    if (x < -0x40) {
        *on |= PDD_DGT_KL;
    }
    if (y > 0x40) {
        *on |= PDD_DGT_KD;
    }
    if (y < -0x40) {
        *on |= PDD_DGT_KU;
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
    offset = frame * VMS_LCD_IMAGE_SIZE;
    for (i = 0; i < 8; i++) {
        ready = pdVmsLcdIsReady(vmsLcdHandles[i]);
        if (ready == 1) {
            PDS_PERIPHERAL *port = pdGetPeripheral(padPortIds[i >> 1]);
            s32 type = port->info->type;

            if (type == ready && (port->support & PAD_SUPPORT_CONTROLLER) == PAD_SUPPORT_CONTROLLER) {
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
void padSetRawReport(s32 value) {
    padRawReport = value;
}

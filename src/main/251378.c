#include "common.h"

extern s32 padStickPrevButtons;

void padStickToButtons(s16 x, s16 y, u32 *trigger, u32 *held) {
    if ((u16)(x + 0x80) >= 0x100) {
        x = 0;
    }
    if ((u16)(y + 0x80) >= 0x100) {
        y = 0;
    }
    if (x > 0x40) {
        *held |= 0x80;
    }
    if (x < -0x40) {
        *held |= 0x40;
    }
    if (y > 0x40) {
        *held |= 0x20;
    }
    if (y < -0x40) {
        *held |= 0x10;
    }
    *trigger = *held & ~padStickPrevButtons;
    padStickPrevButtons = *held;
}

extern void *pdGetPeripheral();
extern s32 pdVmsLcdIsReady();
extern s32 pdVmsLcdWrite();
extern s32 vmsLcdFrame;
extern s32 vmsLcdLastFrame;
extern u8 vmsLcdShown[];
extern u8 padPortIds[];
extern u8 vmsLcdHandles[];

void vmsLcdUpdate(s32 arg0) {
    s32 spr;
    s32 frame;
    s32 offset;
    u32 i;

    frame = vmsLcdFrame;
    offset = frame * 0xC0;
    for (i = 0; i < 8; i++) {
        spr = pdVmsLcdIsReady(vmsLcdHandles[i]);
        if (spr == 1) {
            u8 *p = pdGetPeripheral(padPortIds[i >> 1]);
            s32 a = **(s32 **)(p + 0x30);

            if (a == spr && (*(s32 *)(p + 4) & 0xF06FE) == 0xF06FE) {
                if (vmsLcdShown[i] == 0) {
                    vmsLcdShown[i] = a;
                    pdVmsLcdWrite(vmsLcdHandles[i], arg0 + offset);
                } else if (vmsLcdLastFrame != frame) {
                    pdVmsLcdWrite(vmsLcdHandles[i], arg0 + offset);
                }
            }
        } else {
            vmsLcdShown[i] = 0;
        }
    }
    vmsLcdLastFrame = frame;
}

extern s32 sysVmsWarningEnabled;
extern u8 vmsLcdHandles[];
extern s32 pdVmsLcdIsReady(s32);
extern s32 sysWarningScreen(s32);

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

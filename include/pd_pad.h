/* A controller as the Ninja library's peripheral layer reports it
 * (src/main/pd_peripheral.c). */
#ifndef PD_PAD_H
#define PD_PAD_H

#include "common.h"

typedef struct {
    s32 type; /* 1: a controller */
} PeripheralInfo;

typedef struct {
    u32 id;
    u32 support; /* the buttons and sticks it has */
    u32 on;      /* buttons held */
    u32 off;
    u32 press;   /* went down this frame */
    u32 release;
    u16 r, l;    /* the triggers */
    s16 x1, y1;  /* the sticks */
    s16 x2, y2;
    char *name;
    void *extend;
    u32 old;
    PeripheralInfo *info;
} Peripheral; /* size 0x34 */

extern Peripheral *pdGetPeripheral(u32 port);
extern Peripheral *padGetPeripheral(void *owner);

#endif

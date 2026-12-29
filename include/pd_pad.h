/* A controller as the Ninja library's peripheral layer reports it
 * (src/main/pd_peripheral.c). */
#ifndef PD_PAD_H
#define PD_PAD_H

#include "common.h"

/* the buttons of `on`, `press` and `support` */
#define PDD_DGT_TB 0x0002
#define PDD_DGT_TA 0x0004
#define PDD_DGT_ST 0x0008
#define PDD_DGT_KU 0x0010
#define PDD_DGT_KD 0x0020
#define PDD_DGT_KL 0x0040
#define PDD_DGT_KR 0x0080
#define PDD_DGT_TY 0x0200
#define PDD_DGT_TX 0x0400

/* the buttons that together reset to the console's menu */
#define PAD_SOFT_RESET (PDD_DGT_TB | PDD_DGT_TA | PDD_DGT_ST | PDD_DGT_TY | PDD_DGT_TX)

/* a port's buttons, both triggers and both sticks */
#define PAD_SUPPORT_CONTROLLER 0xF06FE

#define PDD_DEVTYPE_CONTROLLER 1

typedef struct {
    s32 type; /* PDD_DEVTYPE_CONTROLLER */
} PDS_PERIPHERALINFO;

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
    PDS_PERIPHERALINFO *info;
} PDS_PERIPHERAL; /* size 0x34 */

extern PDS_PERIPHERAL *pdGetPeripheral(u32 port);
extern PDS_PERIPHERAL *padGetPeripheral(void *owner);

#endif

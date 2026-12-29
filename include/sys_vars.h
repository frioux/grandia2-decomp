/*
 * Variables of the main executable that the overlays reach through its table
 * at 0x104000 (and its matrix stack, through 0x10200C); names as in
 * config/symbol_addrs.txt.
 */
#ifndef SYS_VARS_H
#define SYS_VARS_H

#include "common.h"

#define vmsLcdFrame (**(s32 **)0x104010)    /* the memory card screen's animation, 0: none */
#define sysDebugMode (**(s32 **)0x104014)   /* SYSTEM.INI's debug key */
#define sysDemoMode (**(s32 **)0x104018)    /* SYSTEM.INI's demo key */
#define sysOptionFlags (**(s32 **)0x10400C) /* bit 0 is cleared by the title */

/* the top of the Ninja matrix stack: 4 by 4, row vectors */
#define njMatrixTop (**(f32 ***)0x10200C)

#endif

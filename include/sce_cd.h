/* Sony's libcdvd structures. */
#ifndef SCE_CD_H
#define SCE_CD_H

#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

#endif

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

/* sceCdStatus */
#define SCECdStatStop 0x00
#define SCECdStatShellOpen 0x01
#define SCECdStatPause 0x0A
#define SCECdStatSeek 0x12
#define SCECdStatEmg 0x20

#endif

#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} S23B218;

extern S23B218 gFldLensFlareColors[8];

void FldLensFlareGetColor(s32 arg0, u16 *arg1) {
    arg0 &= 7;
    arg1[0] = gFldLensFlareColors[arg0].unk0;
    arg1[1] = gFldLensFlareColors[arg0].unk2;
    arg1[2] = gFldLensFlareColors[arg0].unk4;
    arg1[3] = gFldLensFlareColors[arg0].unk6;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} S224F30;

void FldLensFlareSetColor(s32 arg0, S224F30 *arg1) {
    arg0 &= 7;
    if (arg1->x > 0) {
        gFldLensFlareColors[arg0].unk0 = arg1->x;
    }
    gFldLensFlareColors[arg0].unk2 = arg1->y;
    if (arg1->z < 0) {
        gFldLensFlareColors[arg0].unk4 = 0;
    } else if (arg1->z >= 0x100) {
        gFldLensFlareColors[arg0].unk4 = 0xFF;
    } else {
        gFldLensFlareColors[arg0].unk4 = arg1->z;
    }
    gFldLensFlareColors[arg0].unk6 = arg1->w & 1;
}

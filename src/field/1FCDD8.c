#include "common.h"

extern u8 D_247280[];
extern s16 gFieldCamZoomMode;

u8 *FldCamConfigGet(void) {
    return D_247280;
}

s16 FieldCamGetZoomMode(void) {
    return gFieldCamZoomMode;
}

#include "common.h"

extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern s32 gTextMapUseSide;

void TextMapSet(s32 arg0, s32 arg1, s32 arg2, unsigned short arg3) {
    s32 var_t1;
    s16 *temp_new;
    var_t1 = gTextWork;
    if (gTextMapUseSide == 1) {
        var_t1 = gTextSideBitmap;
    }
    temp_new = (u8 *) ((var_t1 + ((arg1 * arg2) * 2)) + (arg0 * 2));
    *temp_new = arg3 & 0xFFFF;
}

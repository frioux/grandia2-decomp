#include "common.h"

extern void njMemCopy16(s32, s32, s32);
extern s32 thTexCodebookFind();

s32 thTexCodebookSave(s32 arg0, s32 arg1) {
    s32 entry;
    entry = thTexCodebookFind();
    if (entry != 0) {
        njMemCopy16(entry, arg1, 0x400);
    }
    return entry;
}

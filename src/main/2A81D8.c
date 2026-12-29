/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceFsFdTable;

void *func_002A81D8(u32 arg0) {
    if (arg0 >= 0x10U) {
        return 0;
    }
    return (s32 *) ((arg0 * 0x10) + ((u8 *) (&_sceFsFdTable)));
}

/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceCdCbCmd;
extern s32 _sceCdReadPos;

s32 sceCdGetReadPos(void) {
    s32 *new_var;
    if (_sceCdCbCmd == 1) {
        new_var = (u8 *) (((s32) (new_var = &_sceCdReadPos)) | 0x20000000);
        return *new_var;
    }
    return 0;
}

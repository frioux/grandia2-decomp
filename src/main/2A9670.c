/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 _sceSifLoadModule(const char *, s32, const char *, s32 *);

s32 sceSifLoadModule(const char *path, s32 length, const char *args) {
    return _sceSifLoadModule(path, length, args, 0);
}

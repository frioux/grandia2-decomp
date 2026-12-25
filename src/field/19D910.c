#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;

s32 func_0019C318(void);
s32 func_0019D840(s32 handle, s32 sound);
void func_00207828(s32 code, char *note);

/* A handle with `sound` on it or being loaded: one that has it already, else a
 * free one. */
s32 SndAlloc(s32 sound) {
    SdStatus status;
    s32 i;
    s32 free;

    for (i = 0; i < D_00237238.count; i++) {
        SndSlot *slot = (SndSlot *)((s32)D_00237238.slots + i * 8);
        do {
        } while (0); /* emits nothing; the disc's registers need it */
        if (slot->used != 0 && slot->sound == sound) {
            if (slot->flags & 1) {
                if (sdGetStatus(i, &status) == -3) {
                    func_0019D840(i, sound);
                }
                return i;
            }
            sdGetStatus(i, &status);
            if (status.type == 4) {
                return i;
            }
        }
    }
    free = func_0019C318();
    if (free == -1) {
        func_00207828(0x70000, 0);
        return -1;
    }
    return func_0019D840(free, sound);
}


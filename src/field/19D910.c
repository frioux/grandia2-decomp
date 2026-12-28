#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;

s32 SndSlotAlloc(void);
extern SndSlot *D_00237244; /* gSndManager.slots */

s32 func_0019D840(s32 handle, s32 sound);
void func_00207828(s32 code, char *note);

/* A handle with `sound` on it or being loaded: one that has it already, else a
 * free one. */
s32 SndAlloc(s32 sound) {
    SdStatus status;
    s32 i;
    s32 free;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = (SndSlot *)((s32)gSndManager.slots + i * 8);
        do { /* matching quirk */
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
    free = SndSlotAlloc();
    if (free == -1) {
        func_00207828(0x70000, 0);
        return -1;
    }
    return func_0019D840(free, sound);
}


/* The same for a given handle. */
s32 SndAssign(s32 handle, s32 sound) {
    SdStatus status;
    s32 i; /* never set: the copy of SndAlloc this is kept its loop variable */
    SndSlot *slot = (SndSlot *)((s32)D_00237244 + handle * 8);

    if (slot->used != 0 && slot->sound == sound) {
        if (slot->flags & 1) {
            if (sdGetStatus(i, &status) == -3) {
                func_0019D840(i, sound);
            }
            return i;
        }
        /* the loop emits nothing; the disc's registers need it */
        do {
            sdGetStatus(i, &status);
            if (status.type == 4) {
                return i;
            }
        } while (0);
    }
    return func_0019D840(handle, sound);
}

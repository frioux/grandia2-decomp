#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;
extern SndSlot *D_00237244; /* D_00237238.slots */
extern s32 D_002467DC;      /* sound number of the background sound; 0: none */
extern s32 D_002467E0;      /* its handle */
extern s32 D_002467E4;      /* its volume */
extern char D_00246750[];   /* error message buffer */
extern char D_0023FFD8[];   /* its format */
extern char D_0023FFE0[];
extern f32 D_00239E08;
extern f32 D_0023722C;

s32 func_0019C318(void);
s32 func_0019C5A0(s32 type);
void func_00207828(s32 code, char *note);
void func_002148A8(f32 *out, f32 *in);

s32 func_0019D840(s32 handle, s32 sound);

/* The same for a given handle. */
s32 func_0019DA48(s32 handle, s32 sound) {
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
        sdGetStatus(i, &status);
        if (status.type == 4) {
            return i;
        }
    }
    return func_0019D840(handle, sound);
}

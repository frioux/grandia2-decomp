#include "common.h"
#include "sd.h"

typedef struct {
    u8 pad0[4];
    s16 handle;
    u8 pad6[6];
    u16 flags;
    u8 padE[0x5E];
} Entry;

typedef struct {
    s32 count;
    Entry *entries;
} Table;

extern Table D_00237238;

s32 SndSetVolume(s32 handle, s32 volume, s32 time);

#define sdGetStatus (*(s32 (**)(s32, SdStatus *))0x10222C)

void func_0019D020(void) {
    s32 i;
    s32 n = D_00237238.count;
    u8 unused[0x20]; /* the frame has room for it */
    SdStatus status;

    for (i = 0; i < n; i++) {
        Entry *e = &D_00237238.entries[i];

        if ((e->flags & 1) && e->handle != -1) {
            sdGetStatus(e->handle, &status);
            if (status.state > 0) {
                SndSetVolume(e->handle, 0, 0x64);
            }
        }
    }
}

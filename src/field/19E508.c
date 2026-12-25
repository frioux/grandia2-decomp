#include "common.h"
#include "sd.h"

typedef struct {
    s16 sound;
    u8 pad2[2];
    s16 handle;
    s16 unk6;
    u8 pad8[4];
    u16 flags;
    u8 padE[0x5E];
} Entry;

typedef struct {
    s32 count;
    Entry *entries;
} Table;

extern Table D_00237238;

#define sdGetStatus (*(s32 (**)(s32, SdStatus *))0x10222C)
#define sdRelease (*(void (**)(s32))0x102240)

/* Starts or stops the looping sound of `sound`. */
s32 func_0019E508(s32 sound, s32 on) {
    SdStatus status;
    s32 i;

    if (sound != 0) {
        for (i = 0; i < D_00237238.count; i++) {
            Entry *e = &D_00237238.entries[i];

            if (e->sound == sound) {
                if (on != 0) {
                    if (e->flags & 1) {
                        return 1;
                    }
                    e->unk6 = 0;
                    e->flags |= 1;
                } else {
                    e->unk6 = 0;
                    {
                        s32 mask = ~1;
                        e->flags &= mask;
                    }
                    if (e->handle < 0) {
                        return 0;
                    }
                    sdGetStatus(e->handle, &status);
                    if (status.state > 0) {
                        sdRelease(e->handle);
                    }
                }
                return 1;
            }
        }
        return 0;
    }
}

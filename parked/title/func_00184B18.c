/* Parked: score 680. The mask of the cleared flag is kept in a register in the disc. */
#include "common.h"
#include "slots.h"

typedef struct {
    s16 id;
    s16 unk2;
    s16 handle;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 flags;
    u8 unkE[0x5E];
} Entry;

typedef struct {
    s32 count;
    Entry *entries;
} List;

extern List titleSndManager;

s32 func_00184B18(s32 id, s32 loop) {
    s32 status[4];
    s32 i;

    if (id != 0) {
        for (i = 0; i < titleSndManager.count; i++) {
            Entry *e = &titleSndManager.entries[i];

            if (e->id == id) {
                if (loop != 0) {
                    if (!(e->flags & 1)) {
                        e->unk6 = 0;
                        e->flags |= 1;
                    }
                } else {
                    e->unk6 = 0;
                    e->flags &= ~1;
                    if ((*(s32 (**)(s32, s32 *))sdGetStatusSlot)(e->handle, status) != -3) {
                        sdStop(e->handle);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

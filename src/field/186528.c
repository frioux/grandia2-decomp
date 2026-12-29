#include "common.h"
#include "field_debug.h"
#include "snd_manager.h"

extern s32 gDebugSoMgrFirst;
extern SoundWork *SndGetManager(void);

/* the sound manager page: 32 of the 64 sound slots */
void DebugSoMgrPage(void) {
    SoundWork *work;
    s32 i;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugSoMgrFirst -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugSoMgrFirst += 1;
        }
        if (gDebugSoMgrFirst < 0) {
            gDebugSoMgrFirst = 0;
        }
    }
    i = 0;
    work = SndGetManager();
    DebugPuts(0x20002, STR_0023DEF0);
    for (; i < 32; i++) {
        s32 n;
        SoundSlot *slot;

        if (gDebugSoMgrFirst + i >= 64) {
            break;
        }
        n = gDebugSoMgrFirst + i;
        slot = &work->slots[n];
        DebugPrintf((i + 3) | 0x20000, STR_0023DF18, n, work->slots[n].used, (s8)slot->flags, work->slots[n].sound,
                    (s8)slot->state, (u16)slot->position, (s8)slot->bank);
    }
}

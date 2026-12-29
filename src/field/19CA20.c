#include "common.h"
#include "field_msg.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
} Entry;

extern s32 D_00237230;
extern s32 D_00246738;
extern s32 D_00246748;

Entry *func_001FCDD8(void);

s32 func_0019CA20(void) {
    Entry *entry;
    s32 handle;
    s32 value;

    D_00246748 = 1;
    entry = func_001FCDD8();
    value = entry->unkA;
    D_00246738 = value;
    (*(s32 (**)(s32, s32 *))0x102210)(1, &D_00246738);
    D_00237230 = 0;
    handle = SndGetStreamHandle();
    if (handle >= 0) {
        if (entry->unk8 == 1) {
            SndSetVolume(handle, 0xEB, 0xF5);
        }
    }
    return 1;
}

/* Hands a bank already in memory to the sound driver. */
void SndLoadBank(s16 *bank) {
    SndSendBank(bank);
}

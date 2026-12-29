#include "common.h"
#include "field_msg.h"
#include "slots.h"
#include "snd_manager.h"

extern SndLimitTable gSndLimits;

s32 SndLimitClear(void) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}

extern SndManager gSndManager;

extern char gSndCommonBankName[];
extern s32 gFieldDataDir;

void SndLoadCommonBank(s16);
void *PartyMemberGet(s32);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
s32 FieldGdFsOpen(char *name, s32 disc);
void *FieldStaticAlloc32(s32 size);

s32 SndInit(void) {
    SndBankRequest unused;
    s32 size;
    s32 sectors;
    s32 i;
    s32 file = FieldGdFsOpen(gSndCommonBankName, gFieldDataDir);
    if (file != 0) {
        s16 *data;
        gdFsGetFileSize(file, &size);
        gdFsGetFileSctSize(file, &sectors);
        data = (*((s16 *(**)(s32)) memAllocSlot))(sectors << 11);
        FieldGdFsRead(file, sectors, data);
        gdFsClose(file);
        SndSendBank(data);
        (*((void (**)(s16 *)) memFreeSlot))(data);
    }
    for (i = 0; i < 4; i++) {
        u8 *member = PartyMemberGet(i);
        if (member != 0) {
            SndLoadCommonBank(*((s16 *) (member + 2)));
        }
    }
    gSndManager.emitterCount = 0;
    gSndManager.emitters = FieldStaticAlloc32(0x1B00);
    gSndManager.slots = FieldStaticAlloc32(0x800);
    gSndManager.slotCount = 0x40;
    for (i = 0; i < 0x100; i++) {
        SndSlot *slot = &gSndManager.slots[i];
        slot->used = 0;
        slot->flags = 0;
        slot->sound = 0;
        slot->state = 0;
        slot->bank = 0;
        slot->position = 0;
    }
    {
        SndManager *m = &gSndManager;

        m->limits.count = 0x10;
        for (i = 0; i < 16; i++) {
            m->limits.entries[i].key = -1;
            m->limits.entries[i].value = 0;
        }
    }
    return 0;
}

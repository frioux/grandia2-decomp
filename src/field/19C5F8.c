#include "common.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    s16 key;
    u16 value;
} Entry17FBD0;
typedef struct {
    s32 count;
    Entry17FBD0 entries[0x100];
} Table17FBD0;
extern Table17FBD0 D_00237248;



s32 SndLimitClear(void) {
    s32 i;
    Table17FBD0 *t = &D_00237248;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}

extern SndManager gSndManager;

typedef struct  {
    s32 unk0;
    s32 sound;
    union {
        s16 *data;
        u8 bytes[4];
    } source;
    s32 unkC;
} Request;
extern char D_0023FFA8[];
extern s32 D_0023A34C;

void SndLoadCommonBank(s16);
void *PartyMemberGet(s32);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
s32 FieldGdFsOpen(char *name, s32 disc);
void *FieldStaticAlloc32(s32 size);

s32 SndInit(void) {
    Request unused;
    s32 size;
    s32 sectors;
    s32 i;
    s32 file = FieldGdFsOpen(D_0023FFA8, D_0023A34C);
    if (file != 0) {
        s16 *data;
        Request r;
        gdFsGetFileSize(file, &size);
        gdFsGetFileSctSize(file, &sectors);
        data = (*((s16 *(**)(s32)) memAllocSlot))(sectors << 11);
        FieldGdFsRead(file, sectors, data);
        gdFsClose(file);
        r.sound = *data;
        r.unk0 = 0;
        r.source.data = data; /* through a union, or the stores come out in another order */
        r.unkC = 0;
        ((void (*)(Request *)) (*((s32 *) 0x102248)))(&r);
        sdFlush();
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
        slot->unk5 = 0;
        slot->unk6 = 0;
    }
    {
        SndManager *m = &gSndManager;

        m->voiceCount = 0x10;
        for (i = 0; i < 16; i++) {
            m->voices[i].sound = -1;
            m->voices[i].unk2 = 0;
        }
    }
    return 0;
}

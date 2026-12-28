#include "common.h"
#include "field_msg.h"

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

extern SndManager D_00237238;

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
void *func_001CEE38(s32);
s32 func_00207BD8(s32 file, s32 sectors, void *buffer);
s32 func_00207D00(char *name, s32 disc);
void *func_00208AE0(s32 size);

s32 SndInit(void) {
    Request unused;
    s32 size;
    s32 sectors;
    s32 i;
    s32 file = func_00207D00(D_0023FFA8, D_0023A34C);
    if (file != 0) {
        s16 *data;
        Request r;
        (*((void (**)(s32, s32 *)) 0x100354))(file, &size);
        (*((s32 (**)(s32, s32 *)) 0x100350))(file, &sectors);
        data = (*((s16 *(**)(s32)) 0x1017A8))(sectors << 11);
        func_00207BD8(file, sectors, data);
        (*((void (**)(s32)) 0x100308))(file);
        r.sound = *data;
        r.unk0 = 0;
        r.source.data = data; /* through a union, or the stores come out in another order */
        r.unkC = 0;
        ((void (*)(Request *)) (*((s32 *) 0x102248)))(&r);
        (*((void (**)(void)) 0x102250))();
        (*((void (**)(s16 *)) 0x101798))(data);
    }
    for (i = 0; i < 4; i++) {
        u8 *member = func_001CEE38(i);
        if (member != 0) {
            SndLoadCommonBank(*((s16 *) (member + 2)));
        }
    }
    D_00237238.emitterCount = 0;
    D_00237238.emitters = func_00208AE0(0x1B00);
    D_00237238.slots = func_00208AE0(0x800);
    D_00237238.slotCount = 0x40;
    for (i = 0; i < 0x100; i++) {
        SndSlot *slot = &D_00237238.slots[i];
        slot->used = 0;
        slot->flags = 0;
        slot->sound = 0;
        slot->state = 0;
        slot->unk5 = 0;
        slot->unk6 = 0;
    }
    {
        SndManager *m = &D_00237238;

        m->voiceCount = 0x10;
        for (i = 0; i < 16; i++) {
            m->voices[i].sound = -1;
            m->voices[i].unk2 = 0;
        }
    }
    return 0;
}

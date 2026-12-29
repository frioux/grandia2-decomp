/*
 * The sound manager: emitters, sound slots, per-type volume limits and sound
 * banks.
 */
#include "common.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"
extern s32 FieldGdFsOpen(char *name, s32 dir);
#include "snd_manager.h"

#define fileOpen (*(void *(**)(s32, s32))afsOpenSlot)
#define memAllocFn (*(void *(**)(s32))memAllocSlot)

typedef struct {
    u8 pad0[8];
    s16 quietStream; /* 1: the stream plays quieter */
    s16 soundControl; /* what sdControl command 1 takes */
} Entry;

typedef struct {
    u8 group;
    u8 file;
} GroupFile;

typedef struct {
    s32 count;
    GroupFile entries[1];
} GroupTable;

extern u8 gFieldMenuOpen;
extern u16 gMsgNotedTimer; /* frames until the noted message is closed */
extern u16 gMsgNotedId; /* that message's id */
extern SndManager gSndManager;
extern f32 gSndDistanceScale;
extern f32 gSndDepthScale;
extern s32 gSndEmittersEnabled;
extern s8 *gSndSlots; /* gSndManager.slots, 8 bytes each */
extern SndLimitTable gSndLimits;
extern char gSndCommonBankName[];
extern s32 gFieldDataDir;
extern char gSndFieldBankName[];
extern s32 gSndBackgroundDucked;
extern s32 gSndSoundControl;
extern GroupTable gSndGroupBankTable;
extern s32 gSndGroupBankId;
extern s32 gFieldMapDir;
extern char gSndGroupBankNameFormat[];
extern char gSndGroupBankName[];

s32 FogIsOn(void);
void FadeGet(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);
void *PartyMemberGet(s32);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
void *FieldStaticAlloc32(s32 size);
void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *buffer);
Entry *FldCamConfigGet(void);
void FieldAfsLoadPartitionRetry(s32 mode, char *format, char *out, s32 count);
s32 FieldAfsOpenRetry(s32 mode, s32 file);
void FieldAfsReadStart(s32 file, s32 sectors, void *buffer);
s32 FieldAfsGetState(s32 file);

void SndLoadCommonBank(); /* SndInit passes a bank number, which it ignores */
s32 SndLimitClear(void);

#define ITypeSize PartyPickTypeSize
#define VEC_SUFFIX I
#include "field_vec_funcs.h"

SndManager *SndGetManager(void) {
    return &gSndManager;
}

void SndSetDistanceScale(f32 value) {
    gSndDistanceScale = value;
}

f32 SndGetDistanceScale(void) {
    return gSndDistanceScale;
}

void SndSetDepthScale(f32 value) {
    gSndDepthScale = value;
}

f32 SndGetDepthScale(void) {
    return gSndDepthScale;
}

void SndSetEmittersEnabled(s32 unused, s32 enabled) {
    gSndEmittersEnabled = enabled;
}

SndEmitter *SndGetEmitter(s32 index) {
    if (index < 0 || index >= gSndManager.emitterCount) {
        return NULL;
    }
    return &gSndManager.emitters[index];
}

s32 SndGetEmitterCount(void) {
    return gSndManager.emitterCount;
}

void SndSetEmitterCount(s32 value) {
    gSndManager.emitterCount = value;
}

s32 SndSlotAlloc(void) {
    s32 i;

    for (i = 0; i < gSndManager.slotCount; i++) {
        if (gSndManager.slots[i].used == 0) {
            gSndManager.slots[i].used = 1;
            return i;
        }
    }
    return -1;
}

s32 SndSlotIsFree(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x100) {
        return 0;
    }
    return gSndSlots[i * sizeof(SndSlot)] == 0;
}

/* refreshes every sound slot from the driver and frees those that have ended */
void SndUpdateSlots(void) {
    s32 i;
    SndStatus status;

    for (i = 0; i < gSndManager.slotCount; i++) {
        SndSlot *slot = &gSndManager.slots[i];

        if ((*(s32 (**)(s32, SndStatus *))sdGetStatusSlot)(i, &status) == 0 && status.state == 0 && !(slot->flags & 1)) {
            slot->used = 0;
            slot->sound = 0;
        }
        slot->state = status.state;
        slot->bank = status.bank;
        slot->position = 0;
        if (status.volume > 0) {
            slot->position = (status.volume >> 8) - 1;
        }
    }
}

s32 SndLimitFind(s32 key) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return i;
        }
    }
    return -1;
}

s32 SndLimitSet(s32 key, s32 value) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == -1) {
            t->entries[i].key = key;
            t->entries[i].value = value;
            break;
        }
        if (t->entries[i].key == key) {
            t->entries[i].value = value;
            break;
        }
    }
    return -1;
}

s32 SndLimitRemove(s32 key) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            t->entries[i].key = 0;
            t->entries[i].value = 0;
        }
    }
    return 0;
}

s32 SndLimitGet(s32 key) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].key == key) {
            return t->entries[i].value;
        }
    }
    return -1;
}

s32 SndLimitClear(void) {
    s32 i;
    SndLimitTable *t = &gSndLimits;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}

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

/* Reads the common sound bank (file 0x82) and hands it to the driver. */
void SndLoadCommonBank(void) {
    void *file;
    s32 size;
    s16 *buffer;
    s32 state;

    do {
        file = fileOpen(0x82, 0);
    } while (file == 0);
    size = afsGetSectors(file);
    buffer = memAllocFn(size << 11);
    do {
        afsRead(file, size, buffer);
        do {
            state = afsGetState(file);
        } while (state == 2);
    } while (state != 3);
    afsClose(file);
    SndSendBank(buffer);
    memFree(buffer);
}

void SndLoadFieldBank(void) {
    s32 position;
    s32 sectors;
    s32 file = FieldGdFsOpen(gSndFieldBankName, gFieldDataDir);
    s16 *buffer;

    gdFsGetFileSize(file, &position);
    gdFsGetFileSctSize(file, &sectors);
    buffer = FieldHeapAlloc(sectors << 11);
    FieldGdFsRead(file, sectors, buffer);
    gdFsClose(file);
    SndSendBank(buffer);
    FieldHeapFree(buffer);
}

void SndManagerReset(void) {
    gSndManager.slotCount = 0x40;
    gSndEmittersEnabled = 1;
    gSndManager.emitterCount = 0;
    SndLimitClear();
}

/* takes up the sound settings of the map's camera config */
s32 SndApplyMapSettings(void) {
    Entry *entry;
    s32 handle;
    s32 value;

    gSndEmittersEnabled = 1;
    entry = FldCamConfigGet();
    value = entry->soundControl;
    gSndSoundControl = value;
    sdControl(1, &gSndSoundControl);
    gSndBackgroundDucked = 0;
    handle = SndGetStreamHandle();
    if (handle >= 0) {
        if (entry->quietStream == 1) {
            SndSetVolume(handle, 0xEB, 0xF5);
        }
    }
    return 1;
}

/* Hands a bank already in memory to the sound driver. */
void SndBankFlush(s16 *bank) {
    SndSendBank(bank);
}

/* Loads the sound bank of the group `id` belongs to. */
s32 SndLoadGroupBank(s32 id) {
    s32 group = (id >> 8) & 0xFF;
    s32 found = 0;
    s32 i;
    u8 file;
    s32 handle;
    s32 sectors;
    s16 *buffer;

    gSndGroupBankId = id;
    for (i = 0; i < gSndGroupBankTable.count; i++) {
        if (gSndGroupBankTable.entries[i].group == group) {
            file = gSndGroupBankTable.entries[i].file;
            found = 1;
            break;
        }
    }
    if (!found) {
        return 1;
    }
    gdFsSetDir(gFieldMapDir);
    { char *name = gSndGroupBankName; FieldAfsLoadPartitionRetry(0x80, gSndGroupBankNameFormat, name, gSndGroupBankTable.count); }
    handle = FieldAfsOpenRetry(0x80, file);
    sectors = (*(s32 (**)(s32))afsGetSectorsSlot)(handle);
    buffer = (*(s16 *(**)(s32))memAllocSlot)(sectors << 11);
    FieldAfsReadStart(handle, sectors, buffer);
    while (FieldAfsGetState(handle) != 3) {
    }
    (*(void (**)(s32))afsCloseSlot)(handle);
    SndSendBank(buffer);
    memFree(buffer);
    return 0;
}

s32 SndSetEmitterValue(s32 id, s32 value) {
    s32 i;
    SndEmitter *e;
    s32 n = gSndManager.emitterCount;

    for (i = 0; i < n; i++) {
        e = &gSndManager.emitters[i];
        if (e->id == id) {
            e->state = value;
            return 1;
        }
    }
    return 0;
}

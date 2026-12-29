// Parked: score 535.
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct  {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct  {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct  {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 state;
    u8 unk5;
    s16 unk6;
} SoundSlot;
typedef struct  {
    s16 key;
    s16 unk2;
} SoundEntry;
typedef struct  {
    s32 voiceCount;
    u8 *voices;
    s32 slotCount;
    SoundSlot *slots;
    s32 entryCount;
    SoundEntry entries[0x10];
} SoundWork;
typedef struct  {
    s32 unk0;
    s32 unk4;
} FileInfo;
extern SoundWork endingSndManager;
extern char D_00183080[];
extern char D_00183088[];
extern void EndingGdFsChangeDirRetry(char *);
extern FileInfo *EndingGdFsOpen(char *, s32);
extern void *EndingHeapAlloc(s32);

s32 SoundInit(void) {
    s32 pad[4];
    SdBankRequest request;
    s32 sector;
    s32 size;
    FileInfo *file;
    s32 i;
    s32 j;
    SoundSlot *slot;
    EndingGdFsChangeDirRetry(D_00183080);
    file = EndingGdFsOpen(D_00183088, 0);
    if (file != 0) {
        (*((void (**)(FileInfo *, s32 *)) gdFsGetFileSizeSlot))(file, &sector);
        (*((void (**)(FileInfo *, s32 *)) gdFsGetFileSctSizeSlot))(file, &size);
        (*((s32 (**)(FileInfo *, s32)) gdFsReqDrvReadSlot))(file, size);
        request.unk0 = 0;
        request.bank = -1;
        request.data = (void *) file->unk4;
        request.unkC = size;
        ((s32 (**)(void *)) sdPrepare_3Slot)[0](&request);
        (*((void (**)(FileInfo *)) gdFsCloseSlot))(file);
        for (j = 0; j < 20; j++) {
            njWaitVSync();
        }
        endingSndManager.voiceCount = 0;
    } else {
        endingSndManager.voiceCount = 0;
    }
    endingSndManager.voices = EndingHeapAlloc(0x1B00);
    endingSndManager.slots = EndingHeapAlloc(0x800);
    endingSndManager.slotCount = 0x40;
    for (i = 0; i < 0x100; i++) {
        slot = &endingSndManager.slots[i];
        slot->used = 0;
        slot->unk1 = 0;
        slot->sound = 0;
        slot->state = 0;
        slot->unk5 = 0;
        slot->unk6 = 0;
    }
    endingSndManager.entryCount = 0x10;
    do {
    }
    while (0);
    for (i = 0; i < 0x10; i++) {
        endingSndManager.entries[i].key = -1;
        endingSndManager.entries[i].unk2 = 0;
    }
    return 0;
}

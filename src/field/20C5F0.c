#include "common.h"
#include "slots.h"

extern s32 gFieldWorkBuffer;
extern s32 gFieldPartyLoadPhase;
extern s32 gFieldDataDir;
extern s32 gFieldPartyChunks;
extern void *gShadowModel;
extern s32 gShadowMode;
extern char D_00244E90[];
extern u8 D_248700[];
extern s32 FieldPartyLoadStep(void);
extern void FieldPartyExtraModelsLoad(void);
extern void FieldAfsLoadPartitionRetry(s32, char *, u8 *, s32);
extern s32 FieldAfsOpenRetry(s32, s32);
extern void FieldAfsReadStart(s32, s32, s32);
extern s32 FieldAfsGetState(s32);
extern void TexChunksLoad(s32, s32);
extern void FileChunkParse(s32, s32, s32);
extern s32 FieldHeapAlloc(s32);

s32 FieldPartyLoad(void) {
    s32 file;
    s32 size;
    s32 data;

    gFieldPartyChunks = gFieldWorkBuffer;
    switch (gFieldPartyLoadPhase) {
    case 0:
        if (FieldPartyLoadStep() == 0) {
            break;
        }
        gFieldPartyLoadPhase++;
    case 1:
        FieldPartyExtraModelsLoad();
        gFieldPartyLoadPhase++;
        break;
    case 2:
        gdFsSetDir(gFieldDataDir);
        FieldAfsLoadPartitionRetry(0x82, D_00244E90, D_248700, 4);
        file = FieldAfsOpenRetry(0x82, 0);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = memAlloc(size << 11);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        TexChunksLoad(data, size << 11);
        (*(void (**)(s32))memFreeSlot)(data);
        gFieldPartyLoadPhase++;
        break;
    case 3:
        file = FieldAfsOpenRetry(0x82, 1);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = FieldHeapAlloc(size << 11);
        FieldAfsReadStart(file, size, data);
        while (FieldAfsGetState(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        FileChunkParse(data, size << 11, gFieldPartyChunks);
        gFieldPartyLoadPhase = 0;
        gShadowMode = 2;
        gShadowModel = ((void **) gFieldPartyChunks)[2];
        return 1;
    }
    return 0;
}

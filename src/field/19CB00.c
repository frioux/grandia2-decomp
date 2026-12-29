#include "common.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    u8 group;
    u8 file;
} GroupFile;

typedef struct {
    s32 count;
    GroupFile entries[1];
} GroupTable;

extern GroupTable gSndGroupBankTable;
extern s32 gSndGroupBankId;
extern s32 gFieldMapDir;
extern char gSndGroupBankNameFormat[];
extern char gSndGroupBankName[];

void FieldAfsLoadPartitionRetry(s32 mode, char *format, char *out, s32 count);
s32 FieldAfsOpenRetry(s32 mode, s32 file);
void FieldAfsReadStart(s32 file, s32 sectors, void *buffer);
s32 FieldAfsGetState(s32 file);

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

#include "common.h"
#include "slots.h"

typedef struct {
    u8 group;
    u8 file;
} GroupFile;

typedef struct {
    s32 count;
    GroupFile entries[1];
} GroupTable;

typedef struct {
    s32 unk0;
    s32 sound;
    void *source;
    s32 unkC;
} Request;

extern GroupTable D_002371A0;
extern s32 D_00237234;
extern s32 D_0023A350;
extern char D_0023FFC0[];
extern char D_00246760[];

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
    Request r;

    D_00237234 = id;
    for (i = 0; i < D_002371A0.count; i++) {
        if (D_002371A0.entries[i].group == group) {
            file = D_002371A0.entries[i].file;
            found = 1;
            break;
        }
    }
    if (!found) {
        return 1;
    }
    gdFsSetDir(D_0023A350);
    { char *name = D_00246760; FieldAfsLoadPartitionRetry(0x80, D_0023FFC0, name, D_002371A0.count); }
    handle = FieldAfsOpenRetry(0x80, file);
    sectors = (*(s32 (**)(s32))afsGetSectorsSlot)(handle);
    buffer = (*(s16 *(**)(s32))memAllocSlot)(sectors << 11);
    FieldAfsReadStart(handle, sectors, buffer);
    while (FieldAfsGetState(handle) != 3) {
    }
    (*(void (**)(s32))afsCloseSlot)(handle);
    r.sound = *buffer;
    r.unk0 = 0;
    r.source = buffer;
    r.unkC = 0;
    do { /* matching quirk */
        sdLoadBank(&r);
    } while (0);
    sdFlush();
    memFree(buffer);
    return 0;
}

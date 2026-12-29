#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern s32 gFieldDataDir;
extern char gSndFieldBankName[];

s32 FieldGdFsOpen(char *name, s32 arg);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *buffer);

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

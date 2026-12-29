#include "common.h"
#include "slots.h"

extern char gFieldCommonTexFileName[];
extern s32 gFieldDataDir;
extern s32 FieldGdFsOpen(char *, s32);
extern s32 FieldGdFsRead(s32, s32, void *);
extern s32 TexEntryLoad(void *);

/* reads a file whole and hands it to TexEntryLoad */
void FieldCommonTexLoad(void) {
    s32 info[2];
    s32 file = FieldGdFsOpen(gFieldCommonTexFileName, gFieldDataDir);
    void *data;

    (*(s32 (**)(s32, s32 *)) gdFsGetFileSizeSlot)(file, &info[0]);
    gdFsGetFileSctSize(file, &info[1]);
    data = (*(void *(**)(s32)) memAllocSlot)(info[1] << 11);
    while (FieldGdFsRead(file, info[1], data) != 0) {
    }
    gdFsClose(file);
    TexEntryLoad(data);
    memFree(data);
}

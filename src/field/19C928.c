#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern s32 D_0023A34C;
extern char D_0023FFB0[];

s32 FieldGdFsOpen(char *name, s32 arg);
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);
void *func_00208B40(s32 size);
void func_00208BF0(void *buffer);

void SndLoadFieldBank(void) {
    s32 position;
    s32 sectors;
    s32 file = FieldGdFsOpen(D_0023FFB0, D_0023A34C);
    s16 *buffer;

    gdFsGetFileSize(file, &position);
    gdFsGetFileSctSize(file, &sectors);
    buffer = func_00208B40(sectors << 11);
    FieldGdFsRead(file, sectors, buffer);
    gdFsClose(file);
    SndSendBank(buffer);
    func_00208BF0(buffer);
}

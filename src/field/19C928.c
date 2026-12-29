#include "common.h"
#include "field_msg.h"

extern s32 D_0023A34C;
extern char D_0023FFB0[];

s32 func_00207D00(char *name, s32 arg);
s32 func_00207BD8(s32 file, s32 sectors, void *buffer);
void *func_00208B40(s32 size);
void func_00208BF0(void *buffer);

void SndLoadFieldBank(void) {
    s32 position;
    s32 sectors;
    s32 file = func_00207D00(D_0023FFB0, D_0023A34C);
    s16 *buffer;

    (*(void (**)(s32, s32 *))0x100354)(file, &position);
    (*(s32 (**)(s32, s32 *))0x100350)(file, &sectors);
    buffer = func_00208B40(sectors << 11);
    func_00207BD8(file, sectors, buffer);
    (*(void (**)(s32))0x100308)(file);
    SndSendBank(buffer);
    func_00208BF0(buffer);
}

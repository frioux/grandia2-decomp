#include "common.h"

extern void *TexEntryFind(s32);

typedef struct {
    u8 pad0[0x40];
    s16 unk40;
} S233A58_temp_v0;

void TexDefaultSetMark(s32 arg0) {
    S233A58_temp_v0 *temp_v0;
    temp_v0 = TexEntryFind(0x1000);
    if (temp_v0 != 0) {
        temp_v0->unk40 = arg0;
    }
}

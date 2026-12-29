#include "common.h"

typedef struct  {
    u8 pad0[0x210];
    s32 unk210;
} Unk00161804;
extern s32 btlStartMode;
extern Unk00161804 *D_00161804;
extern s32 ArchiveRead(s32, s32, s32);
extern u32 D_0016CC04;
extern u32 D_0016CC08;

void func_001166F0(void) {
    if (btlStartMode == 0) {
        D_0016CC04 = ArchiveRead(2, 3, 0);
        if (D_0016CC04 == 0) {
            return;
        }
    } else {
        D_0016CC04 = D_00161804->unk210;
    }
    D_0016CC08 = ArchiveRead(2, 4, 0);
}

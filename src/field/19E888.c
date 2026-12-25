#include "common.h"

extern u8 *D_00236E78; /* the text's working memory */
extern u8 *D_00236E7C;
extern u8 *D_00236E80;
extern u8 D_00236DF9;
extern u8 *D_002467F0;

void func_001A08A8(u8 *texture, s32 value, s32 size);

void func_0019E888(void) {
    D_00236E7C = D_00236E78 + 0x20000;
    D_00236E80 = D_00236E7C + 0x2000;
    D_002467F0 = D_00236E80 + 0x8000;
    func_001A08A8(D_00236E78, 0, 0x20000);
    func_001A08A8(D_00236E7C, 0, 0x2000);
    func_001A08A8(D_00236E80, 0, 0x8000);
    D_00236DF9 = 0xF;
}

#include "common.h"

extern s32 D_00182870; /* the text's working memory */
extern s32 D_00182874;
extern s32 D_00182878;
extern s32 D_00183188;
extern u8 D_0018288C;
extern u8 *func_0017D180(s32 size);
extern void func_0017A5D8(s32 texture, s32 value, s32 size);

/* the field's TextInit (src/field/19E888.c) */
static inline void TextInit(void) {
    D_00182874 = D_00182870 + 0x20000;
    D_00182878 = D_00182874 + 0x2000;
    D_00183188 = D_00182878 + 0x8000;
    func_0017A5D8(D_00182870, 0, 0x20000);
    func_0017A5D8(D_00182874, 0, 0x2000);
    func_0017A5D8(D_00182878, 0, 0x8000);
    D_0018288C = 0xF;
}

void func_001797E0(void) {
    D_00182870 = (s32)func_0017D180(0x2A000);
    TextInit();
}

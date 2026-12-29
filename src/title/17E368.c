#include "common.h"

extern s32 titleTextWork; /* the text's working memory */
extern s32 D_0018BA90;
extern s32 D_0018BA94;
extern s32 D_0018EFA4;
extern u8 D_0018BAA8;
extern u8 *func_00185278(s32 size);
extern void func_0017F1C0(s32 texture, s32 value, s32 size);

/* the field's TextInit (src/field/19E888.c) */
static inline void TextInit(void) {
    D_0018BA90 = titleTextWork + 0x20000;
    D_0018BA94 = D_0018BA90 + 0x2000;
    D_0018EFA4 = D_0018BA94 + 0x8000;
    func_0017F1C0(titleTextWork, 0, 0x20000);
    func_0017F1C0(D_0018BA90, 0, 0x2000);
    func_0017F1C0(D_0018BA94, 0, 0x8000);
    D_0018BAA8 = 0xF;
}

void func_0017E368(void) {
    titleTextWork = (s32)func_00185278(0x2A000);
    TextInit();
}

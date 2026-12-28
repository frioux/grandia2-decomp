/* score 625: the saves and argument copies of the prologue are in another order. */
#include "common.h"

extern s32 func_0025EE60(void *, s32, u8 *);
extern s32 func_0025EE58(void *, s32);
extern s32 func_0025EE40(void);
extern void func_0025EE48(void);
extern void func_00251C28(void *, s32, s32, s32);
extern void func_0025AE08(s32, const char *);
extern void *D_002E4FD0;
extern char D_003FAB00[];

void func_00251AD0(u8 *font, void *text, s16 c, s16 x, s16 y) {
    u8 size[0x10];
    s32 i;
    s32 col;
    do {
    } while (0);
    func_0025EE60(text, c, size);
    font += func_0025EE58(text, c);
    if (func_0025EE40() == 0) {
        for (i = 0; i < (size[1] * size[0]);) {
            u32 bits = *(font++);
            for (col = 0; col < 8; col++) {
                func_00251C28(D_002E4FD0, x + (i % size[0]), y + (i / size[0]), (bits & 0x80) ? (0x6318) : (0x8000));
                i++;
                bits = (bits << 1) & 0xFE;
                if (i >= (size[0] * size[1])) {
                    break;
                }
            }
        }
        func_0025EE48();
    } else {
        func_0025AE08(0xA0003, D_003FAB00);
    }
}

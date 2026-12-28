#include "common.h"

extern void func_00288318(void);
extern void sceMpegAddStrCallback();

void func_00278388(void) {
    func_00288318();
}

s32 func_00278390(void) {
    sceMpegAddStrCallback();
    return 1;
}

extern void func_00278DA8(void *);
void func_002783B0(u8 *p) {
    func_00278DA8(p + 0x48);
}

extern void func_00278E90(void *);
void func_002783B8(u8 *p) {
    func_00278E90(p + 0x48);
}
